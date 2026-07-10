/**
 * @file    matter_platform_map.h
 * @brief   ESP32 / nRF platform mapping for Matter firmware development
 * @req     MAT-REQ-012, MAT-REQ-013
 * @module  Module 4
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_PLATFORM_MAP_H
#define MATTER_PLATFORM_MAP_H

#include "module4/matter_embedded_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    matter_embedded_platform_t platform;
    const char                *sdk_name;
    const char                *build_cmd;
    const char                *matter_example;
    const char                *primary_transport;
    const char                *vscode_extension;
} matter_platform_profile_t;

mtt_status_t matter_platform_get_profile(matter_embedded_platform_t platform,
                                         matter_platform_profile_t *out);
void matter_platform_print_comparison(void);
mtt_status_t matter_platform_select_build_profile(matter_embedded_platform_t platform,
                                                  matter_build_profile_t *out);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_PLATFORM_MAP_H */
