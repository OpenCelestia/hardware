// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * This file is part of Celestia/hardware/soc_platform.
 *
 * ipu_open_retry.c - bounded retry helper for the IPU open sequence.
 * Kept free of vendor headers so the boundary behavior is host-testable
 * (soc_platform/tests/host/test_ipu_open_retry.c): every attempt is either
 * fully successful (returns IPU_RETRY_OK immediately) or fully
 * unsuccessful; the delay runs only between attempts; the last allowed
 * attempt still counts.
 */
#include <stddef.h>

#include "ipu_open_retry.h"

int ipu_open_retry(int attempts, int (*open_fn)(void), void (*delay_fn)(int))
{
    if (attempts <= 0 || open_fn == NULL) {
        return IPU_RETRY_FAILED;
    }

    for (int i = 0; i < attempts; i++) {
        if (open_fn() == 0) {
            return IPU_RETRY_OK;
        }
        if (i + 1 < attempts && delay_fn != NULL) {
            delay_fn(IPU_OPEN_RETRY_DELAY_US);
        }
    }

    return IPU_RETRY_FAILED;
}
