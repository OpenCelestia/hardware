// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * This file is part of Celestia/hardware.
 *
 * Public IPU canvas-blit interface (SoC-neutral).
 * - Reference-counted open/close over the SoC IPU context.
 * - Named queue acquire/release plus the per-frame start/blit/end/wait
 *   sequence, with the vendor surface setup (including the pitch line)
 *   owned by the implementation.
 * - Formats are declared with system_pixel_format_t; only the packed RGB
 *   family is supported. SoCs without the IPU get weak-stub implementations
 *   that report failure at runtime.
 *
 * Framework consumers must use this header instead of the SoC-private
 * hal_ipu_api.h (layering rule: framework only touches hardware/include).
 */
#ifndef HARDWARE_IPU_H
#define HARDWARE_IPU_H

#include <stdbool.h>
#include <stdint.h>

#include "system_pixel_format.h"
#include "ipu_error.h"

#ifdef __cplusplus
extern "C" {
#endif

/** SoC-neutral surface descriptor (packed single-plane). */
typedef struct {
    void *vaddr;              /**< CPU address of the first pixel */
    unsigned long paddr;      /**< Physical address for the IPU engine */
    uint32_t width;           /**< Pixels per line */
    uint32_t height;          /**< Lines */
    uint32_t pitch;           /**< Bytes per line; 0 = tightly packed */
    pixel_format_t format;    /**< Packed RGB family only */
} ipu_surface_desc_t;

/** Rectangle in surface pixel coordinates. */
typedef struct {
    int32_t x;                /**< Left */
    int32_t y;                /**< Top */
    uint32_t width;           /**< Pixels */
    uint32_t height;          /**< Lines */
} ipu_rect_desc_t;

/**
 * @brief Open (or join) the IPU context, reference counted.
 *
 * Retries transient open failures internally (standalone processes race
 * other IPU openers; the desktop joins a live context). Every attempt is
 * either fully successful (reference taken, returns IPU_OK immediately) or
 * fully unsuccessful (no reference taken); the last allowed attempt still
 * returning success is reported as success.
 *
 * @return IPU_OK on success, IPU_ERROR_OPEN_FAILED after all attempts fail.
 */
int ipu_open(void);

/**
 * @brief Release this holder's IPU context reference.
 * @return IPU_OK on success, negative IPU_ERROR_* on failure.
 */
int ipu_close(void);

/**
 * @brief Check whether a pixel format has a packed IPU mapping.
 * @param fmt System pixel format.
 * @return true when ipu_blit_resize() accepts this format.
 */
bool ipu_format_supported(pixel_format_t fmt);

/**
 * @brief Acquire a named IPU command queue.
 * @param name      Queue owner name ("gpu", "camera", "canvas", ...). GPU and
 *                  camera have preferred slots; every other owner gets a
 *                  first-free queue, so a new consumer needs no HAL change.
 * @param queue_id  [out] Receives the queue id (>= 0) on success.
 * @return IPU_OK on success, negative IPU_ERROR_* on failure
 *         (queue_id untouched then).
 */
int ipu_queue_acquire(const char *name, int *queue_id);

/**
 * @brief Release a queue acquired with ipu_queue_acquire().
 * @param queue_id Queue id.
 */
void ipu_queue_release(int queue_id);

/**
 * @brief Run one resize/composite blit: fills the vendor surfaces from the
 *        descriptors, starts the queue, submits the composite, ends and
 *        waits. On submit failure the queue is unwound (end + short wait)
 *        so the per-queue lock is always released.
 * @param queue_id  Queue acquired for this consumer.
 * @param src       Source surface descriptor (staging buffer).
 * @param src_rect  Sampling rectangle inside the source surface.
 * @param dst       Destination surface descriptor (fb offline page).
 * @param dst_rect  Drawing rectangle inside the destination surface.
 * @return IPU_OK on success; negative IPU_ERROR_* on failure
 *         (IPU_ERROR_QUEUE_FAILED on submit failure,
 *          IPU_ERROR_WAIT_TIMEOUT when the done-wait times out).
 */
int ipu_blit_resize(int queue_id, const ipu_surface_desc_t *src,
                    const ipu_rect_desc_t *src_rect,
                    const ipu_surface_desc_t *dst,
                    const ipu_rect_desc_t *dst_rect);

#ifdef __cplusplus
}
#endif
#endif /* HARDWARE_IPU_H */
