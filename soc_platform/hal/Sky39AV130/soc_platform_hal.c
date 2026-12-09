#include "hal_soc_platform_api.h"

#include <string.h>

#include "ak_common.h"
#include "ak_log.h"
#include "system_config.h"

int hal_soc_platform_init(int mode)
{
    sdk_run_config cfg;

    (void)mode;
    (void)config_set_path(CONFIG_PATH_TYPE_LOG, "/tmp/log/");

    memset(&cfg, 0, sizeof(cfg));
    return ak_sdk_init(&cfg) == AK_SUCCESS ? 0 : -1;
}

/*
 * Route app log level into the SDK print layer. Without this the closed
 * libs (AI/VQE/AENC/ECHO) ak_print at their default (verbose) level, which
 * floods — and on AOS shreds — the serial console during talk open.
 * Same wiring as hardware/soc_platform/hal/AnyCloud39AV100_V2.
 */
int hal_soc_platform_set_log_level(int level)
{
    if (level < LOG_LEVEL_ERROR || level > LOG_LEVEL_DEBUG)
        return -1;

    ak_print_set_level(MODULE_ID_ALL, level);
    ak_print_set_syslog_level(MODULE_ID_ALL, level);

    return 0;
}
