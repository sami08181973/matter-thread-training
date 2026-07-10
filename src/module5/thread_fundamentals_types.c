/**
 * @file    thread_fundamentals_types.c
 * @brief   Thread role and device type name helpers
 * @req     MAT-REQ-022
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module5/thread_fundamentals_types.h"

const char *thread_role_display_name(thread_device_role_t role)
{
    switch (role) {
    case THREAD_ROLE_LEADER:     return "Leader";
    case THREAD_ROLE_ROUTER:     return "Router";
    case THREAD_ROLE_REED:       return "REED";
    case THREAD_ROLE_END_DEVICE: return "End Device";
    case THREAD_ROLE_DISABLED:   return "Disabled";
    default:                     return "Unknown";
    }
}

const char *smart_building_device_name(smart_building_device_type_t type)
{
    switch (type) {
    case SMART_BUILDING_DEVICE_LIGHT:  return "Smart Light";
    case SMART_BUILDING_DEVICE_SENSOR: return "Env Sensor";
    case SMART_BUILDING_DEVICE_PLUG:   return "Smart Plug";
    case SMART_BUILDING_DEVICE_HVAC:   return "HVAC Controller";
    case SMART_BUILDING_DEVICE_OTBR:   return "OTBR Gateway";
    default:                           return "Unknown Device";
    }
}
