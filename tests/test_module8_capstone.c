/**
 * @file    test_module8_capstone.c
 * @brief   Unit tests for Module 8 capstone project
 * @req     MAT-REQ-035, MAT-REQ-036, MAT-REQ-037, MAT-REQ-038
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_smart_home.h"
#include "module8/capstone_controller.h"
#include "module8/capstone_e2e_validation.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <assert.h>

static int test_smart_home_design_and_thread(void)
{
    capstone_smart_home_t home;

    matter_diag_init(MTT_LOG_ERROR, NULL);
    assert(capstone_smart_home_init(&home) == MTT_OK);
    assert(capstone_smart_home_start_thread(&home) == MTT_OK);
    assert(home.mesh_ready);
    assert(home.otbr_ready);
    assert(home.thread.joined_devices >= 3U);

    printf("[PASS] test_smart_home_design_and_thread\n");
    return 0;
}

static int test_controller_commission_and_e2e(void)
{
    capstone_smart_home_t home;
    capstone_matter_controller_t ctrl;

    assert(capstone_smart_home_init(&home) == MTT_OK);
    assert(capstone_smart_home_start_thread(&home) == MTT_OK);
    assert(capstone_controller_init(&ctrl, "localhost") == MTT_OK);
    assert(capstone_controller_commission_all(&ctrl, &home) == MTT_OK);
    assert(home.commissioned_count == CAPSTONE_DEVICE_COUNT);
    assert(capstone_e2e_validate(&ctrl, &home) == MTT_OK);

    printf("[PASS] test_controller_commission_and_e2e\n");
    return 0;
}

static int test_interop_and_production_checklist(void)
{
    capstone_smart_home_t home;
    capstone_matter_controller_t ctrl;

    assert(capstone_smart_home_init(&home) == MTT_OK);
    assert(capstone_smart_home_start_thread(&home) == MTT_OK);
    assert(capstone_controller_init(&ctrl, "localhost") == MTT_OK);
    assert(capstone_controller_commission_all(&ctrl, &home) == MTT_OK);
    assert(capstone_interop_validate(&home) == MTT_OK);
    assert(capstone_production_checklist_run(&home) == MTT_OK);

    printf("[PASS] test_interop_and_production_checklist\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_smart_home_design_and_thread();
    failures += test_controller_commission_and_e2e();
    failures += test_interop_and_production_checklist();
    return (failures == 0) ? 0 : 1;
}
