/**
 * @file    matter_ota_workflow.h
 * @brief   Secure OTA firmware update workflow lab
 * @req     MAT-REQ-030, MAT-REQ-031
 * @module  Module 7
 * @caller  module7_lab_main.c, test_module7_security_ota.c
 * @callee  matter_ota.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_OTA_WORKFLOW_H
#define MATTER_OTA_WORKFLOW_H

#include "ota/matter_ota.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_ota_workflow_run(const char *cloud_ota_url);
void matter_ota_workflow_print_stages(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_OTA_WORKFLOW_H */
