/**
 * @file    protocol_compare.c
 * @brief   Protocol comparison — Matter vs Zigbee, BLE, Wi-Fi
 * @req     MAT-REQ-002, MAT-REQ-003
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module1/protocol_compare.h"

#include <stdio.h>

/* Static comparison matrix — aligns with HTML Module 1 presentation table */
static const iot_protocol_traits_t s_protocol_table[IOT_PROTOCOL_COUNT] = {
    {
        IOT_PROTOCOL_WIFI, "Wi-Fi", "L2/L3 (802.11)", "Whole home",
        "Vendor cloud silos", 1, 0
    },
    {
        IOT_PROTOCOL_BLE, "BLE", "L2 (802.15.1)", "Room scale",
        "Commissioning / GATT profiles", 0, 0
    },
    {
        IOT_PROTOCOL_ZIGBEE, "Zigbee", "L3 mesh (802.15.4)", "Whole home mesh",
        "Cluster profile silos", 0, 0
    },
    {
        IOT_PROTOCOL_THREAD, "Thread", "L3 IPv6 mesh (802.15.4)", "Whole home mesh",
        "IP transport for Matter", 1, 1
    },
    {
        IOT_PROTOCOL_MATTER, "Matter", "L7 application (CSA)", "IP anywhere",
        "Unified data model & clusters", 1, 2
    },
};

static const char *s_class_names[IOT_DEVICE_CLASS_COUNT] = {
    "Light", "Thermostat", "Lock", "Sensor", "Hub", "Camera"
};

/**
 * @brief   Resolve protocol enum to display string
 */
const char *iot_protocol_name(iot_protocol_t proto)
{
    if ((unsigned)proto >= IOT_PROTOCOL_COUNT) {
        return "Unknown";
    }
    return s_protocol_table[proto].name;
}

/**
 * @brief   Resolve device class enum to display string
 */
const char *iot_device_class_name(iot_device_class_t cls)
{
    if ((unsigned)cls >= IOT_DEVICE_CLASS_COUNT) {
        return "Other";
    }
    return s_class_names[cls];
}

/**
 * @brief   Print full protocol comparison table
 */
void iot_protocol_print_comparison_table(void)
{
    printf("\n=== Protocol Comparison (Module 1) ===\n");
    printf("%-8s %-8s %-22s %-14s %-28s IP Matter-Role\n",
           "Protocol", "Layer", "Range", "Interop", "Model");

    for (size_t i = 0U; i < IOT_PROTOCOL_COUNT; ++i) {
        const iot_protocol_traits_t *t = &s_protocol_table[i];
        printf("%-8s %-8s %-22s %-14s %-28s %s %u\n",
               t->name,
               t->layer,
               t->range,
               t->interop_model,
               "",
               t->ip_native ? "IPv6" : "No",
               (unsigned)t->matter_role);
    }
}

/**
 * @brief   Explain why Matter was introduced
 */
void iot_protocol_print_matter_rationale(void)
{
    printf("\n=== Why Matter? (CSA Interoperability Goal) ===\n");
    printf("1. Pre-Matter: each vendor used proprietary hubs/apps (Wi-Fi cloud, Zigbee profiles).\n");
    printf("2. Users could not mix brands without multiple gateways and duplicate automations.\n");
    printf("3. Matter standardizes the APPLICATION layer on IP (Wi-Fi, Thread, Ethernet).\n");
    printf("4. BLE remains the primary commissioning transport (QR / manual pairing code).\n");
    printf("5. Thread provides low-power IPv6 mesh; Matter runs identically over Thread or Wi-Fi.\n");
    printf("6. CSA certification ensures clusters (On/Off, Level, etc.) behave consistently.\n");
}
