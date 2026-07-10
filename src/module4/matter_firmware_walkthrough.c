/**
 * @file    matter_firmware_walkthrough.c
 * @brief   Matter SDK structure and firmware walkthrough
 * @req     MAT-REQ-003, MAT-REQ-012, MAT-REQ-013
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_firmware_walkthrough.h"

#include <stdio.h>

static const matter_firmware_component_desc_t s_components[] = {
    { "Radio / PHY",       "esp_wifi / esp_bt",     "802.15.4 SoftDevice", "src/thread/" },
    { "RTOS",              "FreeRTOS (ESP-IDF)",    "Zephyr kernel",       "—" },
    { "Matter Stack",      "esp-matter / CHIP",     "Matter over Zephyr",  "src/matter/" },
    { "Data Model",        "Endpoints / Clusters",  "ZAP / cluster code",  "matter_data_model.c" },
    { "Application",       "main/app_main.c",       "src/main.c",          "mtt_reference_app.c" },
    { "Peripherals",       "driver/gpio, i2c",      "nrfx / devicetree",   "src/virtual_hw/" },
};

void matter_firmware_print_sdk_structure(void)
{
    printf("\n=== Matter SDK Structure (Firmware View) ===\n");
    printf("  Application Layer     — product logic, GPIO, sensors, custom clusters\n");
    printf("  Cluster Layer         — CSA standard + vendor extensions (0xFFF1FCxx)\n");
    printf("  Interaction Model     — read / write / invoke / subscribe\n");
    printf("  Data Model            — nodes, endpoints, attributes, commands, events\n");
    printf("  Secure Transport      — CASE/PASE over IPv6 UDP :5540\n");
    printf("  Network Stack         — Thread (802.15.4) or Wi-Fi / Ethernet\n");
    printf("  RTOS + HAL            — FreeRTOS (ESP-IDF) or Zephyr (Nordic)\n");
    printf("  SDKs: esp-matter | connectedhomeip (CHIP) | nRF Connect SDK\n");
}

void matter_firmware_print_components(void)
{
    size_t n = 0U;
    const matter_firmware_component_desc_t *table = matter_firmware_get_component_table(&n);

    printf("\n=== Firmware Components (ESP32 vs nRF vs Repo) ===\n");
    printf("%-18s %-22s %-22s %s\n", "Component", "ESP32", "nRF52840", "Training Repo");
    for (size_t i = 0U; i < n; ++i) {
        printf("%-18s %-22s %-22s %s\n",
               table[i].name, table[i].esp32_module,
               table[i].nrf_module, table[i].repo_module);
    }
}

void matter_firmware_print_build_process(void)
{
    printf("\n=== Matter Firmware Build Process ===\n");
    printf("  ESP32:  idf.py set-target esp32c3 && idf.py build flash monitor\n");
    printf("  Nordic: west build -b nrf52840dk_nrf52840 && west flash\n");
    printf("  Cloud:  cmake -B build -G Ninja && cmake --build build\n");
    printf("  VS Code: ESP-IDF / nRF Connect extensions integrate build + debug\n");
}

const matter_firmware_component_desc_t *matter_firmware_get_component_table(size_t *count)
{
    if (count != NULL) {
        *count = sizeof(s_components) / sizeof(s_components[0]);
    }
    return s_components;
}
