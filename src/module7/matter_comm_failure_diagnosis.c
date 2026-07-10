/**
 * @file    matter_comm_failure_diagnosis.c
 * @brief   Communication failure diagnosis lab
 * @req     MAT-REQ-032, MAT-REQ-034, MAT-REQ-025
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_comm_failure_diagnosis.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>

mtt_status_t matter_comm_failure_diagnose(matter_comm_failure_type_t failure)
{
    printf("\n=== Diagnose: %s ===\n", matter_comm_failure_name(failure));

    switch (failure) {
    case MATTER_FAILURE_COMMISSION:
        matter_diag_troubleshoot_commission();
        break;
    case MATTER_FAILURE_SESSION:
        printf("  → Verify PASE PIN / CASE certificate chain\n");
        printf("  → Check session_errors counter in matter_diag_stats\n");
        break;
    case MATTER_FAILURE_THREAD:
        printf("  → Verify PAN ID, channel, network key match\n");
        printf("  → Run: ot state, ot ping fd00::...\n");
        printf("  → Wireshark filter: thread.mle\n");
        break;
    case MATTER_FAILURE_INTERACTION:
        printf("  → Verify CASE session active post-commission\n");
        printf("  → Check cluster ID / endpoint / ACL permissions\n");
        break;
    case MATTER_FAILURE_OTA:
        printf("  → Verify SHA-256 hash matches OTA provider manifest\n");
        printf("  → Check cloud OTA URL reachable\n");
        break;
    default:
        return MTT_ERR_INVALID_ARG;
    }

    return MTT_OK;
}

mtt_status_t matter_comm_failure_lab_run(void)
{
    printf("\n=== Communication Failure Diagnosis Lab ===\n");

    (void)matter_comm_failure_diagnose(MATTER_FAILURE_COMMISSION);
    (void)matter_comm_failure_diagnose(MATTER_FAILURE_THREAD);
    (void)matter_comm_failure_diagnose(MATTER_FAILURE_SESSION);
    (void)matter_comm_failure_diagnose(MATTER_FAILURE_OTA);

    printf("[OK] Failure diagnosis walkthrough complete\n");
    return MTT_OK;
}
