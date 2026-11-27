// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * This file is part of Celestia/hardware/soc_platform.
 *
 * Public ipu.h implementation over the SoC-private hal_ipu_* API. Keeps the
 * vendor surface types, the open-retry policy and the per-frame queue
 * sequence inside hardware so framework consumers only see the neutral
 * descriptors from ipu.h.
 */
#define LOG_TAG "HW_IPU_PUBLIC"

#include <stdbool.h>
#include <stdint.h>
#include <unistd.h>

#include "ipu.h"
#include "ipu_open_retry.h"
#include "hal_ipu_api.h"
#include "system_pixel_format.h"
#include "log.h"

/* Same policy the framework consumer used before this wrapper existed. */
#define IPU_PUBLIC_WAIT_DONE_MS     1000
#define IPU_PUBLIC_WAIT_FAIL_MS     200

/**
 * @brief Map a system pixel format to the vendor packed format enum.
 * @param fmt     System pixel format.
 * @param ipu_fmt Vendor IPU format (only meaningful on success).
 * @return 0 on success, -1 when there is no packed mapping.
 */
static int ipu_public_format(pixel_format_t fmt, int *ipu_fmt)
{
#if HAL_HAS_AK_IPU && !defined(__CHIP_AK3918AV130_SERIES)
    switch (fmt) {
    case SYSTEM_PIXEL_FORMAT_RGB565:
        *ipu_fmt = IPU_COLOR_FMT_PACKED_RGB565;
        return 0;
    case SYSTEM_PIXEL_FORMAT_BGR565:
        *ipu_fmt = IPU_COLOR_FMT_PACKED_BGR565;
        return 0;
    case SYSTEM_PIXEL_FORMAT_RGB24:
        *ipu_fmt = IPU_COLOR_FMT_PACKED_RGB24;
        return 0;
    case SYSTEM_PIXEL_FORMAT_BGR24:
        *ipu_fmt = IPU_COLOR_FMT_PACKED_BGR24;
        return 0;
    default:
        return -1;
    }
#else
    (void)fmt;
    (void)ipu_fmt;
    return -1;
#endif
}

static int ipu_public_open_once(void)
{
    return hal_ipu_open();
}

static void ipu_public_delay_us(int us)
{
    usleep((useconds_t)us);
}

int ipu_open(void)
{
    if (ipu_open_retry(IPU_OPEN_RETRY_ATTEMPTS, ipu_public_open_once,
                       ipu_public_delay_us) != IPU_RETRY_OK) {
        /* Exhausted retries: rare startup race, worth one error line. */
        log_error("IPU open failed after %d attempts", IPU_OPEN_RETRY_ATTEMPTS);
        return IPU_ERROR_OPEN_FAILED;
    }
    return IPU_OK;
}

int ipu_close(void)
{
    if (hal_ipu_close() != 0) {
        return IPU_ERROR_CLOSE_FAILED;
    }
    return IPU_OK;
}

bool ipu_format_supported(pixel_format_t fmt)
{
    int tmp = 0;
    return ipu_public_format(fmt, &tmp) == 0;
}

int ipu_queue_acquire(const char *name, int *queue_id)
{
    int q = -1;
    if (name == NULL || queue_id == NULL) {
        return IPU_ERROR_INVALID_PARAM;
    }
    if (hal_ipu_get_default_queue(name, &q) != 0) {
        /* Expected when the consumer disables its IPU route; keep quiet. */
        return IPU_ERROR_QUEUE_FAILED;
    }
    *queue_id = q;
    return IPU_OK;
}

void ipu_queue_release(int queue_id)
{
    hal_ipu_free_queue(queue_id);
}

int ipu_blit_resize(int queue_id, const ipu_surface_desc_t *src,
                    const ipu_rect_desc_t *src_rect,
                    const ipu_surface_desc_t *dst,
                    const ipu_rect_desc_t *dst_rect)
{
    if (queue_id < 0 || src == NULL || src_rect == NULL ||
        dst == NULL || dst_rect == NULL ||
        src->vaddr == NULL || dst->vaddr == NULL) {
        return IPU_ERROR_INVALID_PARAM;
    }

#if !HAL_HAS_AK_IPU || defined(__CHIP_AK3918AV130_SERIES)
    /* This SoC has no IPU engine: the whole operation is unsupported,
     * regardless of pixel format. hal_ipu_api.h always defines
     * HAL_HAS_AK_IPU as 0 or 1, so test the VALUE, not defined(). */
    (void)src;
    (void)src_rect;
    (void)dst;
    (void)dst_rect;
    return IPU_ERROR_NOT_SUPPORTED;
#else
    int src_fmt = 0;
    int dst_fmt = 0;
    if (ipu_public_format(src->format, &src_fmt) != 0 ||
        ipu_public_format(dst->format, &dst_fmt) != 0) {
        /* Config-level mistake; warn once per call pattern is enough here. */
        return IPU_ERROR_FORMAT_UNSUPPORTED;
    }

    IPU_SURFACE_S src_surface;
    IPU_SURFACE_S dst_surface;
    hal_ipu_setup_surface(&src_surface, (IPU_COLOR_FMT_E)src_fmt,
                          src->width, src->height, src->paddr);
    if (src->pitch != 0 && src->pitch != src_surface.stPlant[0].u32PitchLine) {
        src_surface.stPlant[0].u32PitchLine = src->pitch;
    }
    hal_ipu_setup_surface(&dst_surface, (IPU_COLOR_FMT_E)dst_fmt,
                          dst->width, dst->height, dst->paddr);
    if (dst->pitch != 0) {
        dst_surface.stPlant[0].u32PitchLine = dst->pitch;
    }

    IPU_RECT_S src_r = { src_rect->x, src_rect->y,
                         src_rect->width, src_rect->height };
    IPU_RECT_S dst_r = { dst_rect->x, dst_rect->y,
                         dst_rect->width, dst_rect->height };

    if (hal_ipu_start_queue(queue_id) != 0) {
        return IPU_ERROR_QUEUE_FAILED;
    }

    int ret = hal_ipu_composite_resize(queue_id, &src_surface, &src_r,
                                       &dst_surface, &dst_r);
    if (ret != 0) {
        /* Drop the queued command; wait_done() releases the queue lock. */
        hal_ipu_end_queue(queue_id, false, false);
        hal_ipu_wait_done(queue_id, IPU_PUBLIC_WAIT_FAIL_MS);
        return IPU_ERROR_QUEUE_FAILED;
    }

    hal_ipu_end_queue(queue_id, true, true);
    if (hal_ipu_wait_done(queue_id, IPU_PUBLIC_WAIT_DONE_MS) != 0) {
        return IPU_ERROR_WAIT_TIMEOUT;
    }

    return IPU_OK;
#endif
}
