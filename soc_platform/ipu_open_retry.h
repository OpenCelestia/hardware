// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * This file is part of Celestia/hardware/soc_platform.
 */
/* ipu_open_retry.h - bounded retry helper for the IPU open sequence.
 * Free of vendor headers so the boundary behavior is host-testable. */
#ifndef HARDWARE_IPU_OPEN_RETRY_H
#define HARDWARE_IPU_OPEN_RETRY_H

#ifdef __cplusplus
extern "C" {
#endif

/** Open attempts allowed before reporting failure. */
#define IPU_OPEN_RETRY_ATTEMPTS   20
/** Sleep between attempts, microseconds (never after the last one). */
#define IPU_OPEN_RETRY_DELAY_US   100000

/** Helper result codes; the caller maps them to module error codes. */
#define IPU_RETRY_OK              0
#define IPU_RETRY_FAILED          (-1)

/**
 * @brief Run open_fn up to `attempts` times, returning on first success.
 *
 * Every attempt is either fully successful (returns IPU_RETRY_OK
 * immediately) or fully unsuccessful; the delay runs only between attempts;
 * the last allowed attempt still counts and its success is reported as
 * success.
 *
 * @param attempts  Maximum number of open_fn calls (> 0).
 * @param open_fn   Underlying open call.
 * @param delay_fn  Sleep function called with IPU_OPEN_RETRY_DELAY_US
 *                  between attempts; may be NULL.
 * @return IPU_RETRY_OK on the first successful attempt,
 *         IPU_RETRY_FAILED when all attempts fail.
 */
int ipu_open_retry(int attempts, int (*open_fn)(void), void (*delay_fn)(int));

#ifdef __cplusplus
}
#endif
#endif /* HARDWARE_IPU_OPEN_RETRY_H */
