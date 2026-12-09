// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * Unified BLE HAL: atbm_ble / atbm_ble_legacy / hci_kernel / none.
 * Does not start NimBLE or BlueZ hosts — apps own the stack after HCI is ready.
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#include "ble_hw.h"
#include "wifi.h"
#include "log.h"
#include "system_macros.h"

#define LOG_TAG "HAL BLE"

static int s_ble_started;

static int ble_path_exists(const char *path)
{
    struct stat st;

    return (path && stat(path, &st) == 0) ? 1 : 0;
}

static int ble_ko_loaded(const char *mod)
{
    FILE *fp;
    char line[160];
    size_t n;

    if (!mod || !mod[0])
        return 0;
    n = strlen(mod);
    fp = fopen("/proc/modules", "r");
    if (!fp)
        return 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, mod, n) == 0 && (line[n] == ' ' || line[n] == '\t')) {
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

static void ble_hw_kill_hosts(void)
{
    SYSCALL("killall nimble_linux nimble_hogp nimble_hogp_3334 ble_prov muse_pair 2>/dev/null");
}

static int ble_hw_wait_path(const char *path, int retries)
{
    int i;

    for (i = 0; i < retries; i++) {
        if (ble_path_exists(path))
            return 0;
        usleep(200000);
    }
    return -1;
}

#if defined(CONFIG_BLE_STACK_NONE) || defined(CONFIG_BLE_TRANSPORT_NONE)

int ble_hw_start(void)
{
    return HARDWARE_WIFI_ERROR_NOT_SUPPORTED;
}

int ble_hw_stop(void)
{
    return HARDWARE_WIFI_OK;
}

int ble_hw_is_ready(void)
{
    return 0;
}

#elif defined(CONFIG_BLE_TRANSPORT_ATBM_BLE)

int ble_hw_start(void)
{
    ble_hw_kill_hosts();

    if (ble_path_exists("/dev/atbm_ioctl")) {
        s_ble_started = 1;
        log_info("BLE HCI ready (atbm_ble /dev/atbm_ioctl)");
        return HARDWARE_WIFI_OK;
    }

    if (ble_ko_loaded("ATBM6162_wifi_sdio")) {
        log_info("ATBM6162 without BLE bridge; reload wifi_bt_comb=1");
        SYSCALL("rmmod ATBM6162_wifi_sdio 2>/dev/null");
        usleep(500000);
        if (!ble_path_exists("/usr/modules/ATBM6162_wifi_sdio.ko")) {
            log_error("ATBM6162_wifi_sdio.ko missing");
            return HARDWARE_WIFI_ERROR_NOT_SUPPORTED;
        }
        SYSCALL("insmod /usr/modules/ATBM6162_wifi_sdio.ko wifi_bt_comb=1 atbm_printk_mask=0");
    } else {
        if (!ble_ko_loaded("cfg80211") && ble_path_exists("/usr/modules/cfg80211.ko"))
            SYSCALL("insmod /usr/modules/cfg80211.ko");
        if (!ble_path_exists("/usr/modules/ATBM6162_wifi_sdio.ko")) {
            log_error("ATBM6162_wifi_sdio.ko missing");
            return HARDWARE_WIFI_ERROR_NOT_SUPPORTED;
        }
        SYSCALL("insmod /usr/modules/ATBM6162_wifi_sdio.ko wifi_bt_comb=1 atbm_printk_mask=0");
    }

    if (ble_hw_wait_path("/dev/atbm_ioctl", 15) != 0) {
        log_error("/dev/atbm_ioctl did not appear");
        return HARDWARE_WIFI_ERROR_OPERATION_FAILED;
    }

    s_ble_started = 1;
    log_info("BLE HCI ready (atbm_ble wifi_bt_comb=1)");
    return HARDWARE_WIFI_OK;
}

int ble_hw_stop(void)
{
    /* Combo: never rmmod ATBM6162_wifi_sdio (would kill WiFi). */
    ble_hw_kill_hosts();
    s_ble_started = 0;
    return HARDWARE_WIFI_OK;
}

int ble_hw_is_ready(void)
{
    return ble_path_exists("/dev/atbm_ioctl") ? 1 : 0;
}

#elif defined(CONFIG_BLE_TRANSPORT_HCI_KERNEL)

int ble_hw_start(void)
{
    ble_hw_kill_hosts();
    if (s_ble_started && ble_path_exists("/sys/class/bluetooth/hci0"))
        return HARDWARE_WIFI_OK;

    SYSCALL("hciconfig hci0 up 2>/dev/null");
    if (ble_hw_wait_path("/sys/class/bluetooth/hci0", 10) != 0) {
        log_error("hci0 not available (hci_kernel)");
        return HARDWARE_WIFI_ERROR_NOT_SUPPORTED;
    }

    s_ble_started = 1;
    log_info("BLE HCI ready (hci_kernel hci0)");
    return HARDWARE_WIFI_OK;
}

int ble_hw_stop(void)
{
    ble_hw_kill_hosts();
    s_ble_started = 0;
    return HARDWARE_WIFI_OK;
}

int ble_hw_is_ready(void)
{
    return ble_path_exists("/sys/class/bluetooth/hci0") ? 1 : 0;
}

#else /* atbm_ble_legacy or unset: independent atbm_ble.ko / miio */

static int ble_hw_host_is_miio(void)
{
    return ble_path_exists("/usr/sbin/miio_client") ? 1 : 0;
}

int ble_hw_start(void)
{
    if (ble_hw_host_is_miio()) {
        if (s_ble_started && ble_ko_loaded("atbm_ble"))
            return HARDWARE_WIFI_OK;
        if (!ble_path_exists("/usr/modules/atbm_ble.ko")) {
            log_error("atbm_ble.ko missing");
            return HARDWARE_WIFI_ERROR_NOT_SUPPORTED;
        }
        if (!ble_ko_loaded("atbm_ble")) {
            SYSCALL("insmod /usr/modules/atbm_ble.ko");
            if (!ble_ko_loaded("atbm_ble")) {
                log_error("insmod atbm_ble.ko failed");
                return HARDWARE_WIFI_ERROR_OPERATION_FAILED;
            }
        }
        ble_hw_kill_hosts();
        s_ble_started = 1;
        log_info("BLE HCI ready (atbm_ble_legacy, miio_client)");
        return HARDWARE_WIFI_OK;
    }

    if (s_ble_started)
        return HARDWARE_WIFI_OK;
    if (ble_path_exists("/usr/modules/atbm_ble.ko"))
        SYSCALL("insmod /usr/modules/atbm_ble.ko");
    if (ble_path_exists("/usr/sbin/nimble_linux"))
        SYSCALL("/usr/sbin/nimble_linux &");
    s_ble_started = 1;
    log_info("BLE HCI ready (atbm_ble_legacy)");
    return HARDWARE_WIFI_OK;
}

int ble_hw_stop(void)
{
    ble_hw_kill_hosts();
    if (ble_path_exists("/usr/modules/atbm_ble.ko"))
        SYSCALL("rmmod atbm_ble 2>/dev/null");
    s_ble_started = 0;
    return HARDWARE_WIFI_OK;
}

int ble_hw_is_ready(void)
{
    if (ble_hw_host_is_miio())
        return ble_ko_loaded("atbm_ble") ? 1 : 0;
    return s_ble_started ? 1 : 0;
}

#endif
