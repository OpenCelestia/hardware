// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * Private BLE HAL outlet (ATBM + other vendor + kernel HCI).
 * wifi_hw.c forwards wifi_hw_device.ble_* here.
 * See docs/architecture/ble_unified_nimble_bluez.md.
 */
#ifndef HARDWARE_WIFI_BLE_HW_H
#define HARDWARE_WIFI_BLE_HW_H

#ifdef __cplusplus
extern "C" {
#endif

int ble_hw_start(void);
int ble_hw_stop(void);
int ble_hw_is_ready(void);

#ifdef __cplusplus
}
#endif

#endif /* HARDWARE_WIFI_BLE_HW_H */
