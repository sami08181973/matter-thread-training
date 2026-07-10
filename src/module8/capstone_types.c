/**
 * @file    capstone_types.c
 * @brief   Capstone type helpers
 * @req     MAT-REQ-035
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_types.h"

const char *capstone_device_name(capstone_device_type_t type)
{
    switch (type) {
    case CAPSTONE_DEVICE_LIGHT:  return "Smart Light";
    case CAPSTONE_DEVICE_PLUG:   return "Smart Plug";
    case CAPSTONE_DEVICE_SENSOR: return "Environmental Sensor";
    default:                     return "Unknown";
    }
}
