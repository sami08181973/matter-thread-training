/**
 * @file    matter_embedded_types.h
 * @brief   Matter embedded development types — platforms, firmware, build targets
 * @req     MAT-REQ-012, MAT-REQ-013, MAT-REQ-015
 * @module  Module 4 — Matter Embedded Development
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_EMBEDDED_TYPES_H
#define MATTER_EMBEDDED_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_EXTENDED_NODE_ID_DEFAULT   0xEEFF001122334455ULL
#define MATTER_EXTENDED_ENDPOINT_ID       1U
#define MATTER_EXTENDED_MAX_CLUSTERS      4U

typedef enum {
    MATTER_PLATFORM_ESP32     = 0,
    MATTER_PLATFORM_NRF52840  = 1,
    MATTER_PLATFORM_CLOUD_VHW = 2
} matter_embedded_platform_t;

typedef enum {
    MATTER_BUILD_CMAKE    = 0,
    MATTER_BUILD_IDF_PY   = 1,
    MATTER_BUILD_WEST     = 2
} matter_build_system_t;

typedef enum {
    MATTER_FW_COMPONENT_RADIO      = 0,
    MATTER_FW_COMPONENT_RTOS       = 1,
    MATTER_FW_COMPONENT_MATTER_STACK = 2,
    MATTER_FW_COMPONENT_DATA_MODEL = 3,
    MATTER_FW_COMPONENT_APP_LOGIC  = 4,
    MATTER_FW_COMPONENT_PERIPHERAL = 5,
    MATTER_FW_COMPONENT_COUNT      = 6
} matter_firmware_component_t;

typedef struct {
    const char *name;
    const char *esp32_module;
    const char *nrf_module;
    const char *repo_module;
} matter_firmware_component_desc_t;

typedef struct {
    matter_embedded_platform_t platform;
    matter_build_system_t      build_system;
    const char                *target_chip;
    const char                *sdk_path;
    bool                       cloud_fallback;
} matter_build_profile_t;

const char *matter_platform_name(matter_embedded_platform_t platform);
const char *matter_build_system_name(matter_build_system_t system);
const char *matter_firmware_component_name(matter_firmware_component_t component);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_EMBEDDED_TYPES_H */
