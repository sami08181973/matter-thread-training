/**
 * @file    module4_lab_main.c
 * @brief   Module 4 hands-on lab — Matter Embedded Development
 * @details SDK structure, ESP32/nRF platforms, build process, custom clusters,
 *          extend Matter application with custom device capability.
 *
 * @req     MAT-REQ-012, MAT-REQ-013, MAT-REQ-014, MAT-REQ-015
 * @module  Module 4
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module1/matter_sdk_layers.h"
#include "module4/matter_firmware_walkthrough.h"
#include "module4/matter_platform_map.h"
#include "module4/matter_build_config.h"
#include "module4/matter_extended_app.h"
#include "module4/matter_custom_capability.h"

#include <stdio.h>
#include <stdbool.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_gpio.h"
#include "mtt_cloud_config.h"
#endif

static mtt_status_t module4_connect_virtual_esp32(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);

    printf("\n[Virtual ESP32] Connecting %s to %s:%u ...\n",
           cfg.vhw.device_id, cfg.vhw.host, (unsigned)cfg.vhw.port);

    mtt_status_t st = vhw_gpio_init(&cfg.vhw);
    if (st == MTT_OK) {
        printf("[Virtual ESP32] Firmware peripheral backend ready.\n");
    }
    return st;
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for virtual ESP32 demo.\n");
    return MTT_OK;
#endif
}

int main(void)
{
    matter_extended_app_t app;
    matter_build_profile_t build_esp;
    matter_build_profile_t build_nrf;
    matter_build_profile_t build_cloud;

    printf("=============================================================\n");
    printf(" Module 4: Matter Embedded Development\n");
    printf(" SDK Structure · ESP32/nRF · Build · Custom Clusters\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_sdk_print_stack();
    matter_firmware_print_sdk_structure();
    matter_firmware_print_components();
    matter_firmware_print_build_process();
    matter_platform_print_comparison();

    if (matter_platform_select_build_profile(MATTER_PLATFORM_ESP32, &build_esp) == MTT_OK) {
        printf("\n--- ESP32 Build ---\n");
        (void)matter_build_run_pipeline(&build_esp);
    }

    if (matter_platform_select_build_profile(MATTER_PLATFORM_NRF52840, &build_nrf) == MTT_OK) {
        printf("\n--- nRF52840 Build ---\n");
        (void)matter_build_run_pipeline(&build_nrf);
    }

    if (matter_platform_select_build_profile(MATTER_PLATFORM_CLOUD_VHW, &build_cloud) == MTT_OK) {
        printf("\n--- Cloud Virtual HW Build (this lab) ---\n");
        (void)matter_build_run_pipeline(&build_cloud);
    }

    if (matter_extended_app_init(&app, MATTER_EXTENDED_NODE_ID_DEFAULT,
                                 MATTER_PLATFORM_CLOUD_VHW) != MTT_OK) {
        fprintf(stderr, "[ERR] Extended app init failed.\n");
        return 1;
    }

    matter_extended_app_print_firmware_tree(&app);

    if (matter_custom_capability_lab_run(&app) != MTT_OK) {
        fprintf(stderr, "[ERR] Custom capability lab failed.\n");
        return 1;
    }

    matter_extended_app_print_firmware_tree(&app);

    if (module4_connect_virtual_esp32() != MTT_OK) {
        fprintf(stderr, "[WARN] Virtual ESP32 not connected (start cloud simulator).\n");
    }

    printf("\n[OK] Module 4 lab complete.\n");
    printf("     HTML GUI: docs/modules/module4/index.html\n");
    printf("     ESP-IDF: docs/install/esp-idf.html\n");
    printf("     Nordic:  docs/install/nordic-sdk.html\n");
    return 0;
}
