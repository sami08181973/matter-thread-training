/**
 * @file    test_module7_security_ota.c
 * @brief   Unit tests for Module 7 — security, OTA, debugging
 * @req     MAT-REQ-027, MAT-REQ-029, MAT-REQ-030, MAT-REQ-031, MAT-REQ-032
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_secure_commissioning_lab.h"
#include "module7/matter_secure_communication_lab.h"
#include "module7/matter_ota_workflow.h"
#include "module7/matter_comm_failure_diagnosis.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <assert.h>

static int test_secure_commissioning_and_communication(void)
{
    matter_secure_commission_result_t result;

    matter_diag_init(MTT_LOG_ERROR, NULL);
    assert(matter_secure_commissioning_lab_run(&result) == MTT_OK);
    assert(result.commissioned);
    assert(result.pase.established);
    assert(result.case_session.established);
    assert(matter_secure_communication_lab_run(&result.case_session) == MTT_OK);

    printf("[PASS] test_secure_commissioning_and_communication\n");
    return 0;
}

static int test_ota_workflow(void)
{
    assert(matter_ota_workflow_run("http://localhost:8080/ota/test.bin") == MTT_OK);
    assert(matter_ota_get_state() == MATTER_OTA_STATE_COMPLETE);

    printf("[PASS] test_ota_workflow\n");
    return 0;
}

static int test_failure_diagnosis(void)
{
    assert(matter_comm_failure_diagnose(MATTER_FAILURE_THREAD) == MTT_OK);
    assert(matter_comm_failure_lab_run() == MTT_OK);

    printf("[PASS] test_failure_diagnosis\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_secure_commissioning_and_communication();
    failures += test_ota_workflow();
    failures += test_failure_diagnosis();
    return (failures == 0) ? 0 : 1;
}
