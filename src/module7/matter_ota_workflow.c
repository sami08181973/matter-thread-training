/**
 * @file    matter_ota_workflow.c
 * @brief   Secure OTA workflow lab
 * @req     MAT-REQ-030, MAT-REQ-031
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_ota_workflow.h"
#include "module7/matter_security_model_types.h"

#include <stdio.h>

static void ota_progress_cb(matter_ota_state_t state, uint8_t percent, void *ctx)
{
    (void)ctx;
    printf("[OTA] %s — %u%%\n", matter_ota_state_name(state), (unsigned)percent);
}

void matter_ota_workflow_print_stages(void)
{
    printf("\n=== OTA Workflow Stages (MAT-REQ-030) ===\n");
    printf("  1. QueryProvider — discover OTA image on provider\n");
    printf("  2. Download      — stream image from cloud URL\n");
    printf("  3. Verify        — SHA-256 integrity check (MAT-REQ-031)\n");
    printf("  4. Apply         — bank swap / reboot\n");
    printf("  5. Notify        — report new firmware version\n");
}

mtt_status_t matter_ota_workflow_run(const char *cloud_ota_url)
{
    matter_ota_image_info_t info;
    const uint8_t image[] = "MATTER_OTA_TRAINING_IMAGE_V2";
    mtt_status_t st;

    printf("\n=== Secure OTA Deployment Lab ===\n");
    matter_ota_workflow_print_stages();

    matter_ota_init();

    info.version    = 2U;
    info.image_size = sizeof(image) - 1U;
    info.image_url  = (cloud_ota_url != NULL) ? cloud_ota_url : "http://localhost:8080/ota/firmware.bin";

    st = matter_ota_start(&info, ota_progress_cb, NULL);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_ota_verify_integrity(image, sizeof(image) - 1U, NULL);
    if (st != MTT_OK) {
        printf("[FAIL] OTA integrity verification failed\n");
        return st;
    }
    printf("[OK] SHA-256 integrity verification passed\n");

    st = matter_ota_apply();
    if (st != MTT_OK) {
        return st;
    }

    printf("[OK] OTA state: %s — firmware v%u deployed\n",
           matter_ota_state_name(matter_ota_get_state()), info.version);
    return MTT_OK;
}
