/**
 * @file    test_module3_commissioning.c
 * @brief   Unit tests for Module 3 — Smart Plug commissioning & interaction
 * @req     MAT-REQ-007, MAT-REQ-008, MAT-REQ-009, MAT-REQ-010, MAT-REQ-011
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module3/matter_pairing_flow.h"
#include "module3/smart_plug_system.h"
#include "module3/matter_interaction_lab.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

static int test_smart_plug_design(void)
{
    smart_plug_system_t plug;

    assert(smart_plug_system_design(&plug, SMART_PLUG_NODE_ID_DEFAULT) == MTT_OK);
    assert(plug.node.endpoint_count == 1U);
    assert(plug.cluster_count == 1U);
    assert(plug.device_type == MATTER_DEVICE_TYPE_ON_OFF_PLUG_IN_UNIT);

    printf("[PASS] test_smart_plug_design\n");
    return 0;
}

static int test_qr_commissioning_flow(void)
{
    matter_pairing_config_t cfg;
    matter_pairing_result_t result;

    matter_diag_init(MTT_LOG_ERROR, NULL);
    assert(matter_pairing_security_init() == MTT_OK);

    memset(&cfg, 0, sizeof(cfg));
    cfg.vendor_id       = SMART_PLUG_VENDOR_ID_DEFAULT;
    cfg.product_id      = SMART_PLUG_PRODUCT_ID_DEFAULT;
    cfg.controller      = MATTER_CONTROLLER_CHIP_TOOL;
    cfg.controller_addr = "127.0.0.1";
    cfg.timeout_ms      = 30000U;

    assert(matter_pairing_flow_commission_qr(&cfg, &result) == MTT_OK);
    assert(result.commissioned);
    assert(result.final_phase == MATTER_PHASE_OPERATIONAL);
    assert(strlen(result.payload.qr_payload) > 0U);
    assert(strlen(result.payload.manual_code) > 0U);
    assert(result.pase_session.established);
    assert(result.case_session.established);

    printf("[PASS] test_qr_commissioning_flow\n");
    return 0;
}

static int test_manual_commissioning_and_interaction(void)
{
    matter_pairing_config_t cfg;
    matter_pairing_result_t result;
    smart_plug_system_t plug;
    bool on = false;

    memset(&cfg, 0, sizeof(cfg));
    cfg.vendor_id       = SMART_PLUG_VENDOR_ID_DEFAULT;
    cfg.product_id      = SMART_PLUG_PRODUCT_ID_DEFAULT;
    cfg.controller      = MATTER_CONTROLLER_MOBILE_APP;
    cfg.controller_addr = "localhost";
    cfg.timeout_ms      = 30000U;

    assert(smart_plug_system_design(&plug, 0x1234ULL) == MTT_OK);
    assert(matter_pairing_flow_commission_manual(&cfg, &result) == MTT_OK);
    assert(result.commissioned);

    plug.commissioned = true;
    assert(matter_interaction_lab_run(&plug) == MTT_OK);

    assert(smart_plug_read_on_off(&plug, &on) == MTT_OK);
    assert(!on);

    printf("[PASS] test_manual_commissioning_and_interaction\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_smart_plug_design();
    failures += test_qr_commissioning_flow();
    failures += test_manual_commissioning_and_interaction();
    return (failures == 0) ? 0 : 1;
}
