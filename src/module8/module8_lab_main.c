/**
 * @file    module8_lab_main.c
 * @brief   Module 8 Capstone — Matter-over-Thread Smart Home Solution
 * @details End-to-end integration: Smart Light, Smart Plug, Environmental Sensor,
 *          Thread mesh, OTBR, Matter Controller, E2E validation.
 *
 * @req     MAT-REQ-035, MAT-REQ-036, MAT-REQ-037, MAT-REQ-038
 * @module  Module 8
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module8/capstone_walkthrough.h"
#include "module8/capstone_smart_home.h"
#include "module8/capstone_controller.h"
#include "module8/capstone_e2e_validation.h"
#include "module7/matter_ota_workflow.h"

#include "diagnostics/matter_diagnostics.h"
#include "security/matter_security.h"
#include "virtual_hw/vhw_gpio.h"
#include "virtual_hw/vhw_sensor.h"
#include "virtual_hw/vhw_actuator.h"

#include <stdio.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "mtt_cloud_config.h"
#endif

static mtt_status_t module8_init_cloud_vhw(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    vhw_cloud_config_t cloud;

    mtt_cloud_config_load(&cfg);
    cloud = cfg.vhw;

    printf("\n[Cloud VHW] Initializing virtual ESP32/nRF backend %s @ %s:%u\n",
           cloud.device_id, cloud.host, (unsigned)cloud.port);

    mtt_status_t st = vhw_gpio_init(&cloud);
    if (st != MTT_OK) {
        return st;
    }
    st = vhw_sensor_init(&cloud);
    if (st != MTT_OK) {
        return st;
    }
    return vhw_actuator_init(&cloud);
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for cloud virtual hardware.\n");
    return MTT_OK;
#endif
}

int main(void)
{
    capstone_smart_home_t home;
    capstone_matter_controller_t controller;
    const char *controller_addr = "localhost";
    const char *ota_url = "http://localhost:8080/ota/firmware.bin";

#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);
    controller_addr = cfg.controller_addr;
    ota_url = cfg.ota_url;
#endif

    printf("=============================================================\n");
    printf(" Module 8: Capstone — Matter-over-Thread Smart Home\n");
    printf(" Light · Plug · Sensor · OTBR · Controller · E2E Validation\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_diag_init(MTT_LOG_INFO, NULL);

    capstone_print_project_overview();
    capstone_print_integration_layers();
    capstone_print_testing_strategy();
    capstone_print_cloud_lab_guide();

    if (module8_init_cloud_vhw() != MTT_OK) {
        fprintf(stderr, "[WARN] Cloud virtual hardware init failed.\n");
    }

    if (capstone_smart_home_init(&home) != MTT_OK) {
        fprintf(stderr, "[ERR] Smart home init failed.\n");
        return 1;
    }

    capstone_smart_home_print_architecture(&home);

    if (capstone_smart_home_start_thread(&home) != MTT_OK) {
        fprintf(stderr, "[ERR] Thread mesh / OTBR failed.\n");
        return 1;
    }

    if (capstone_controller_init(&controller, controller_addr) != MTT_OK) {
        fprintf(stderr, "[ERR] Matter Controller init failed.\n");
        return 1;
    }

    if (capstone_controller_commission_all(&controller, &home) != MTT_OK) {
        fprintf(stderr, "[ERR] Device commissioning failed.\n");
        return 1;
    }

    if (capstone_e2e_validate(&controller, &home) != MTT_OK) {
        fprintf(stderr, "[ERR] E2E validation failed.\n");
        return 1;
    }

    if (capstone_interop_validate(&home) != MTT_OK) {
        fprintf(stderr, "[ERR] Interoperability validation failed.\n");
        return 1;
    }

    if (matter_ota_workflow_run(ota_url) != MTT_OK) {
        fprintf(stderr, "[WARN] OTA workflow failed (non-fatal for capstone).\n");
    }

    if (capstone_production_checklist_run(&home) != MTT_OK) {
        fprintf(stderr, "[ERR] Production checklist failed.\n");
        return 1;
    }

    matter_diag_dump_network_state();
    matter_security_deinit();

#ifdef MTT_ENABLE_CLOUD_HTTP
    vhw_actuator_deinit();
    vhw_sensor_deinit();
    vhw_gpio_deinit();
#endif

    printf("\n[OK] Module 8 Capstone complete.\n");
    printf("     HTML GUI: docs/modules/module8/index.html\n");
    printf("     Reference: build/src/mtt_reference_app.exe\n");
    printf("     Cloud VHW: http://localhost:8080/health\n");
    return 0;
}
