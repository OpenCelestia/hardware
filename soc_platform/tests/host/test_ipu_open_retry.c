// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * This file is part of Celestia/hardware/soc_platform.
 *
 * Host unit test for ipu_open_retry(): verifies the retry boundary exactly
 * as required by the develop_tmp re-review (compliance recheck item 1) --
 * first-attempt success, success after k failures, success on the last
 * allowed attempt, and the exact call count on total failure.
 */
#include <stdio.h>

#include "ipu_open_retry.h"

static int calls;                /* open_fn invocations for the current case */
static int fail_first;           /* number of leading failures to inject */

static int open_stub(void)
{
    calls++;
    return (calls <= fail_first) ? -1 : 0;
}

static int sleep_calls;
static void delay_stub(int us)
{
    (void)us;
    sleep_calls++;
}

static int checks;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (cond) {                                                        \
            checks++;                                                      \
        } else {                                                           \
            fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            return 1;                                                      \
        }                                                                  \
    } while (0)

int main(void)
{
    /* 1. first attempt succeeds: one call, success, no delay. */
    calls = fail_first = 0;
    sleep_calls = 0;
    CHECK(ipu_open_retry(20, open_stub, delay_stub) == IPU_RETRY_OK);
    CHECK(calls == 1);
    CHECK(sleep_calls == 0);

    /* 2. k failures then success: exactly k+1 calls, success, k-1 delays. */
    calls = 0;
    fail_first = 5;
    sleep_calls = 0;
    CHECK(ipu_open_retry(20, open_stub, delay_stub) == IPU_RETRY_OK);
    CHECK(calls == 6);
    CHECK(sleep_calls == 5);

    /* 3. success on the last allowed attempt: reported as success. */
    calls = 0;
    fail_first = 19;
    sleep_calls = 0;
    CHECK(ipu_open_retry(20, open_stub, delay_stub) == IPU_RETRY_OK);
    CHECK(calls == 20);
    CHECK(sleep_calls == 19);

    /* 4. all attempts fail: exact call count, failure result. */
    calls = 0;
    fail_first = 1000000;        /* never succeeds */
    sleep_calls = 0;
    CHECK(ipu_open_retry(20, open_stub, delay_stub) == IPU_RETRY_FAILED);
    CHECK(calls == 20);
    CHECK(sleep_calls == 19);

    printf("test_ipu_open_retry: %d checks OK\n", checks);
    return 0;
}
