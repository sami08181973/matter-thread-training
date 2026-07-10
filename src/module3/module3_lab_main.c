/**
 * @file    module3_lab_main.c
 * @brief   Module 3 hands-on lab — Commissioning & Interaction Model
 * @details Commission a Matter Smart Plug via QR/Manual flow, establish PASE/CASE,
 *          then demonstrate Interaction Model on virtual ESP32 or physical ESP32.
 *
 * @req     MAT-REQ-007, MAT-REQ-008, MAT-REQ-009, MAT-REQ-010, MAT-REQ-011, MAT-REQ-034
 * @module  Module 3
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module3/matter_commissioning_walkthrough.h"
#include "module3/matter_pairing_flow.h"
#include "module3/smart_plug_system.h"
#include "module3/matter_interaction_lab.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_gpio.h"
#include "virtual_hw/vhw_actuator.h"
#include "mtt_cloud_config.h"
#endif

static mtt_status_t module3_connect_virtual_esp32(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);

    printf("\n[Virtual ESP32] Connecting %s to %s:%u ...\n",
           cfg.vhw.device_id, cfg.vhw.host, (unsigned)cfg.vhw.port);

    mtt_status_t st = vhw_gpio_init(&cfg.vhw);
    if (st == MTT_OK) {
        (void)vhw_actuator_init(&cfg.vhw);
        printf("[Virtual ESP32] Ready for smart plug relay control (cloud simulator).\n");
    }
    return st;
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for virtual ESP32 demo.\n");
    return MTT_OK;
#endif
}

int main(void)
{
    matter_pairing_config_t pairing_cfg;
    matter_pairing_result_t pairing_result;
    smart_plug_system_t plug;
    const char *controller_addr = "localhost";

    printf("=============================================================\n");
    printf(" Module 3: Matter Commissioning & Interaction Model\n");
    printf(" Smart Plug Ecosystem Commissioning Lab\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_diag_init(MTT_LOG_INFO, NULL);

    matter_commissioning_print_ble_flow();
    matter_commissioning_print_qr_flow();
    matter_commissioning_print_secure_sessions();
    matter_commissioning_print_interaction_model();
    matter_commissioning_print_ecosystem_tools();

    if (matter_pairing_security_init() != MTT_OK) {
        fprintf(stderr, "[ERR] Security init failed.\n");
        return 1;
    }

#ifdef MTT_ENABLE_CLOUD_HTTP
    {
        mtt_cloud_config_t cloud;
        mtt_cloud_config_load(&cloud);
        controller_addr = cloud.controller_addr;
    }
#endif

    if (smart_plug_system_design(&plug, SMART_PLUG_NODE_ID_DEFAULT) != MTT_OK) {
        fprintf(stderr, "[ERR] Smart plug design failed.\n");
        return 1;
    }
    smart_plug_print_hierarchy(&plug);
    (void)smart_plug_identify_components(&plug);

    memset(&pairing_cfg, 0, sizeof(pairing_cfg));
    pairing_cfg.vendor_id       = SMART_PLUG_VENDOR_ID_DEFAULT;
    pairing_cfg.product_id      = SMART_PLUG_PRODUCT_ID_DEFAULT;
    pairing_cfg.controller      = MATTER_CONTROLLER_CLOUD_SIM;
    pairing_cfg.controller_addr = controller_addr;
    pairing_cfg.timeout_ms      = 60000U;

    printf("\n=== Commission Smart Plug (QR Code) ===\n");
    if (matter_pairing_flow_commission_qr(&pairing_cfg, &pairing_result) != MTT_OK) {
        fprintf(stderr, "[ERR] QR commissioning failed.\n");
        return 1;
    }
    matter_pairing_print_result(&pairing_result);
    plug.commissioned = pairing_result.commissioned;

    printf("\n=== Commission Smart Plug (Manual Code) ===\n");
    pairing_cfg.controller = MATTER_CONTROLLER_CHIP_TOOL;
    if (matter_pairing_flow_commission_manual(&pairing_cfg, &pairing_result) != MTT_OK) {
        fprintf(stderr, "[ERR] Manual commissioning failed.\n");
        return 1;
    }
    matter_pairing_print_result(&pairing_result);

    if (matter_interaction_lab_run(&plug) != MTT_OK) {
        fprintf(stderr, "[ERR] Interaction model lab failed.\n");
        return 1;
    }

    if (module3_connect_virtual_esp32() != MTT_OK) {
        fprintf(stderr, "[WARN] Virtual ESP32 not connected (start cloud simulator).\n");
    }

    printf("\n[OK] Module 3 lab complete.\n");
    printf("     HTML GUI: docs/modules/module3/index.html\n");
    printf("     CHIP Tool parity: python tools/commission_sim.py\n");
    printf("     Virtual HW: http://localhost:8080/health\n");
    return 0;
}
