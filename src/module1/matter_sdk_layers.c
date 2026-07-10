/**
 * @file    matter_sdk_layers.c
 * @brief   Matter SDK / CSA stack layer training model
 * @req     MAT-REQ-003, MAT-REQ-004
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module1/matter_sdk_layers.h"

#include <stdio.h>

static const matter_sdk_layer_t s_layers[] = {
    { 0, "Physical Radio",   "802.15.4 / 802.11",  "—",
      "Wi-Fi, BLE, Thread radio hardware or cloud VHW" },
    { 1, "IPv6 Transport",   "Thread / Wi-Fi / Eth", "src/thread/",
      "Thread mesh, IPv6 routing, OTBR border router" },
    { 2, "Matter Transport", "UDP port 5540",       "src/security/",
      "CASE/PASE secure sessions over IP" },
    { 3, "Interaction Model","Commands/Attributes", "src/matter/matter_interaction.c",
      "Invoke, read, write, subscribe" },
    { 4, "Data Model",       "Nodes/Endpoints",     "src/matter/matter_data_model.c",
      "Hierarchical device description" },
    { 5, "Clusters",         "CSA cluster specs",   "src/matter/matter_cluster_std.c",
      "On/Off, Level, Temperature, custom FFFC" },
    { 6, "Commissioning",    "PASE + CASE",         "src/matter/matter_commissioning.c",
      "QR code, manual code, fabric join" },
    { 7, "Application",      "Product logic",       "src/main/mtt_reference_app.c",
      "GPIO, sensors, actuators via virtual HW" },
};

/**
 * @brief   Retrieve the static Matter SDK layer table
 */
const matter_sdk_layer_t *matter_sdk_get_layers(size_t *count)
{
    if (count != NULL) {
        *count = sizeof(s_layers) / sizeof(s_layers[0]);
    }
    return s_layers;
}

/**
 * @brief   Print Matter SDK layer stack
 */
void matter_sdk_print_stack(void)
{
    size_t n = 0U;
    const matter_sdk_layer_t *layers = matter_sdk_get_layers(&n);

    printf("\n=== Matter SDK Stack (Training Repo Mapping) ===\n");
    for (size_t i = 0U; i < n; ++i) {
        printf("  [%u] %-18s | Spec: %-20s | Repo: %-30s\n",
               (unsigned)layers[i].layer_index,
               layers[i].layer_name,
               layers[i].csa_spec_ref,
               layers[i].repo_module);
        printf("       %s\n", layers[i].description);
    }
}

/**
 * @brief   Print CSA ecosystem overview
 */
void matter_sdk_print_csa_ecosystem(void)
{
    printf("\n=== CSA (Connectivity Standards Alliance) Ecosystem ===\n");
    printf("- Formed from Zigbee Alliance evolution; Matter is the unifying IP standard.\n");
    printf("- Members: silicon vendors, OEMs, cloud platforms (Google, Apple, Amazon, etc.).\n");
    printf("- Certification: device attestation, test harness, interoperability events.\n");
    printf("- Matter SDK: esp-matter (ESP-IDF), connectedhomeip (CHIP), nRF Connect SDK.\n");
    printf("- This lab uses a portable C reference mapped to those SDK concepts.\n");
}
