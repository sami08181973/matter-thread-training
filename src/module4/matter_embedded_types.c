/**
 * @file    matter_embedded_types.c
 * @brief   Embedded platform type name helpers
 * @req     MAT-REQ-012
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_embedded_types.h"

const char *matter_platform_name(matter_embedded_platform_t platform)
{
    switch (platform) {
    case MATTER_PLATFORM_ESP32:     return "ESP32 (ESP-IDF + esp-matter)";
    case MATTER_PLATFORM_NRF52840:  return "nRF52840 (nRF Connect SDK)";
    case MATTER_PLATFORM_CLOUD_VHW: return "Cloud Virtual Hardware (CMake)";
    default:                        return "Unknown Platform";
    }
}

const char *matter_build_system_name(matter_build_system_t system)
{
    switch (system) {
    case MATTER_BUILD_CMAKE:  return "CMake + Ninja";
    case MATTER_BUILD_IDF_PY: return "idf.py (ESP-IDF)";
    case MATTER_BUILD_WEST:   return "west (Zephyr / Nordic)";
    default:                  return "Unknown Build";
    }
}

const char *matter_firmware_component_name(matter_firmware_component_t component)
{
    switch (component) {
    case MATTER_FW_COMPONENT_RADIO:        return "Radio / PHY";
    case MATTER_FW_COMPONENT_RTOS:         return "RTOS (FreeRTOS / Zephyr)";
    case MATTER_FW_COMPONENT_MATTER_STACK: return "Matter Stack (CHIP)";
    case MATTER_FW_COMPONENT_DATA_MODEL:   return "Data Model";
    case MATTER_FW_COMPONENT_APP_LOGIC:    return "Application Logic";
    case MATTER_FW_COMPONENT_PERIPHERAL:   return "Peripheral Drivers";
    default:                               return "Unknown Component";
    }
}
