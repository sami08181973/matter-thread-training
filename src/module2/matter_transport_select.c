/**
 * @file    matter_transport_select.c
 * @brief   Matter transport layer selection implementation
 * @req     MAT-REQ-007, MAT-REQ-019
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module2/matter_transport_select.h"

#include <stdio.h>

static const char *s_transport_names[MATTER_TRANSPORT_COUNT] = {
    "BLE (Commissioning)",
    "Thread (IPv6 mesh)",
    "Wi-Fi (IPv6)",
    "Ethernet (IPv6)"
};

/**
 * @brief   Resolve transport enum to display name
 */
const char *matter_transport_name(matter_transport_layer_t layer)
{
    if ((unsigned)layer >= MATTER_TRANSPORT_COUNT) {
        return "Unknown";
    }
    return s_transport_names[layer];
}

/**
 * @brief   Resolve device type ID to CSA name
 */
const char *matter_device_type_name(uint16_t device_type)
{
    switch (device_type) {
    case MATTER_DEVICE_TYPE_ON_OFF_LIGHT:         return "On/Off Light";
    case MATTER_DEVICE_TYPE_DIMMABLE_LIGHT:         return "Dimmable Light";
    case MATTER_DEVICE_TYPE_COLOR_TEMP_LIGHT:       return "Color Temperature Light";
    case MATTER_DEVICE_TYPE_EXTENDED_COLOR_LIGHT:   return "Extended Color Light";
    case MATTER_DEVICE_TYPE_BRIDGED_NODE:           return "Bridged Node";
    default:                                        return "Custom Device Type";
    }
}

/**
 * @brief   Recommend operational transport for a product profile
 *
 * @details Selection rules (training):
 *          - Battery + mesh relay  -> Thread
 *          - Mains + high bandwidth -> Wi-Fi or Ethernet
 *          - Default smart bulb mains -> Thread (Matter-over-Thread lab default)
 *          - Commissioning always BLE regardless of operational choice
 */
mtt_status_t matter_transport_select(const matter_transport_profile_t *profile,
                                     matter_transport_choice_t *choice)
{
    if (profile == NULL || choice == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    choice->commissioning = MATTER_TRANSPORT_BLE;

    if (profile->bandwidth_high && profile->mains_powered) {
        choice->operational = MATTER_TRANSPORT_WIFI;
        choice->rationale =
            "High bandwidth + mains power: Wi-Fi operational (color/OTA heavy).";
    } else if (profile->needs_mesh_relay || !profile->mains_powered) {
        choice->operational = MATTER_TRANSPORT_THREAD;
        choice->rationale =
            "Mesh relay or battery: Thread IPv6 mesh (low power, OTBR).";
    } else if (profile->mains_powered) {
        choice->operational = MATTER_TRANSPORT_THREAD;
        choice->rationale =
            "Mains-powered smart bulb: Matter-over-Thread (training default).";
    } else {
        choice->operational = MATTER_TRANSPORT_THREAD;
        choice->rationale = "Default: Thread for Matter-over-Thread lab.";
    }

    return MTT_OK;
}

/**
 * @brief   Print Matter transport layer architecture overview
 */
void matter_transport_print_architecture(void)
{
    printf("\n=== Matter Transport Layers (Module 2) ===\n");
    printf("  Commissioning : BLE (QR / manual pairing code, PASE session)\n");
    printf("  Operational   : Thread | Wi-Fi | Ethernet (IPv6, UDP :5540)\n");
    printf("  Application   : Matter clusters (identical on all transports)\n");
    printf("\n  Virtual HW lab: MTT_DEVICE_ID=virtual-esp32-001 over HTTP :8080\n");
    printf("  Physical ESP32: esp-matter + ESP-IDF (optional, same data model)\n");
}
