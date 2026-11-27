// SPDX-License-Identifier: Apache-2.0
/*
 * Copyright (C) 2026 Guangzhou Anyka Microelectronics Co., Ltd.
 *
 * Weak fallback for SoCs that have no hal_ipu.c (e.g. Sky39AV130) but still
 * build with CONFIG_HW_CAMERA / CONFIG_HW_GPU. Every symbol declared in
 * hal_ipu_api.h is defined here as weak, so that hal_ipu_public.c links on
 * those chips and degrades gracefully instead of failing at link time.
 * On SoCs that do ship hal_ipu.c the strong definitions win; nothing here
 * is ever called.
 */

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#include "hal_ipu_api.h"

__attribute__((weak)) int hal_ipu_open(void)
{
    return -1;
}

__attribute__((weak)) int hal_ipu_close(void)
{
    return 0;
}

__attribute__((weak)) int hal_ipu_force_close(void)
{
    return 0;
}

__attribute__((weak)) bool hal_ipu_is_initialized(void)
{
    return false;
}

__attribute__((weak)) int hal_ipu_alloc_queue(int *queue_id_out)
{
    (void)queue_id_out;
    return -1;
}

__attribute__((weak)) int hal_ipu_free_queue(int queue_id)
{
    (void)queue_id;
    return 0;
}

__attribute__((weak)) int hal_ipu_get_default_queue(const char *module_name, int *queue_id_out)
{
    (void)module_name;
    (void)queue_id_out;
    return -1;
}

__attribute__((weak)) int hal_ipu_start_queue(int queue_id)
{
    (void)queue_id;
    return -1;
}

__attribute__((weak)) int hal_ipu_end_queue(int queue_id, bool sync, bool wait)
{
    (void)queue_id;
    (void)sync;
    (void)wait;
    return 0;
}

__attribute__((weak)) int hal_ipu_wait_done(int queue_id, int timeout_ms)
{
    (void)queue_id;
    (void)timeout_ms;
    return -1;
}

__attribute__((weak)) IPU_COLOR_TYPE_E hal_ipu_get_color_type(IPU_COLOR_FMT_E fmt)
{
    (void)fmt;
    return (IPU_COLOR_TYPE_E)0;
}

__attribute__((weak)) IPU_ALPHA_CHN_E hal_ipu_get_alpha_channel(IPU_COLOR_FMT_E fmt)
{
    (void)fmt;
    return (IPU_ALPHA_CHN_E)0;
}

__attribute__((weak)) void hal_ipu_setup_surface(IPU_SURFACE_S *surface,
                                                 IPU_COLOR_FMT_E format,
                                                 unsigned int width,
                                                 unsigned int height,
                                                 unsigned long phy_addr)
{
    (void)format;
    (void)width;
    (void)height;
    (void)phy_addr;
    if (surface != NULL) {
        memset(surface, 0, sizeof(*surface));
    }
}

__attribute__((weak)) int hal_ipu_quick_copy(int queue_id,
                                             IPU_SURFACE_S *src, IPU_RECT_S *src_rect,
                                             IPU_SURFACE_S *dst, IPU_RECT_S *dst_rect)
{
    (void)queue_id;
    (void)src;
    (void)src_rect;
    (void)dst;
    (void)dst_rect;
    return -1;
}

__attribute__((weak)) int hal_ipu_composite_resize(int queue_id,
                                                   IPU_SURFACE_S *src, IPU_RECT_S *src_rect,
                                                   IPU_SURFACE_S *dst, IPU_RECT_S *dst_rect)
{
    (void)queue_id;
    (void)src;
    (void)src_rect;
    (void)dst;
    (void)dst_rect;
    return -1;
}

__attribute__((weak)) int hal_ipu_scale_crop_with_format(int queue_id,
                                                         unsigned long in_phy_addr,
                                                         unsigned int iw, unsigned int ih,
                                                         IPU_RECT_S *in_rect,
                                                         IPU_COLOR_FMT_E in_format,
                                                         unsigned long out_phy_addr,
                                                         unsigned int ow, unsigned int oh,
                                                         IPU_COLOR_FMT_E out_format)
{
    (void)queue_id;
    (void)in_phy_addr;
    (void)iw;
    (void)ih;
    (void)in_rect;
    (void)in_format;
    (void)out_phy_addr;
    (void)ow;
    (void)oh;
    (void)out_format;
    return -1;
}

__attribute__((weak)) int hal_ipu_rotate_with_format(int queue_id,
                                                     unsigned long in_phy_addr,
                                                     unsigned int iw, unsigned int ih,
                                                     IPU_COLOR_FMT_E in_format,
                                                     unsigned long out_phy_addr,
                                                     unsigned int ow, unsigned int oh,
                                                     IPU_COLOR_FMT_E out_format,
                                                     int rotation_degrees)
{
    (void)queue_id;
    (void)in_phy_addr;
    (void)iw;
    (void)ih;
    (void)in_format;
    (void)out_phy_addr;
    (void)ow;
    (void)oh;
    (void)out_format;
    (void)rotation_degrees;
    return -1;
}

__attribute__((weak)) int hal_ipu_blend(int queue_id,
                                        IPU_SURFACE_S *bg, IPU_RECT_S *bg_rect,
                                        IPU_SURFACE_S *fg, IPU_RECT_S *fg_rect,
                                        IPU_SURFACE_S *dst, IPU_RECT_S *dst_rect)
{
    (void)queue_id;
    (void)bg;
    (void)bg_rect;
    (void)fg;
    (void)fg_rect;
    (void)dst;
    (void)dst_rect;
    return -1;
}

__attribute__((weak)) int hal_ipu_quick_fill(int queue_id,
                                             IPU_SURFACE_S *dst, IPU_RECT_S *dst_rect,
                                             uint32_t color)
{
    (void)queue_id;
    (void)dst;
    (void)dst_rect;
    (void)color;
    return -1;
}
