// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * This file is part of Celestia/hardware.
 *
 * Error codes for the public IPU canvas-blit interface (ipu.h).
 * Module id allocated in system_error.h (HARDWARE_MODULE_IPU, 0x0B).
 */
#ifndef HARDWARE_IPU_ERROR_H
#define HARDWARE_IPU_ERROR_H

#include "system_error.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Success. */
#define IPU_OK                          0
/** Invalid parameter (NULL descriptor, bad queue id, zero surface). */
#define IPU_ERROR_INVALID_PARAM         SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_INVALID_PARAM)
/** IPU context not opened. */
#define IPU_ERROR_NOT_INIT              SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_NOT_INIT)
/** Format has no packed IPU mapping, or this SoC has no IPU engine. */
#define IPU_ERROR_FORMAT_UNSUPPORTED    SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_NOT_SUPPORTED)
/** Operation not supported (e.g. blit requested on an IPU-less SoC). */
#define IPU_ERROR_NOT_SUPPORTED         SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_NOT_SUPPORTED)
/** IPU context open failed (including exhausted retries). */
#define IPU_ERROR_OPEN_FAILED           SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_OPERATION_FAILED)
/** Queue acquire/start/submit failed. */
#define IPU_ERROR_QUEUE_FAILED          SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_OPERATION_FAILED)
/** Queue/context close failed. */
#define IPU_ERROR_CLOSE_FAILED          SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_OPERATION_FAILED)
/** Wait-for-done timed out (distinct code so callers can tell it apart). */
#define IPU_ERROR_WAIT_TIMEOUT          SYSTEM_ERROR_CODE(HARDWARE_DOMAIN, HARDWARE_MODULE_IPU, ERROR_TIMEOUT)

#ifdef __cplusplus
}
#endif
#endif /* HARDWARE_IPU_ERROR_H */
