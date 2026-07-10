/**
 * @file    matter_secure_commissioning_lab.c
 * @brief   Secure commissioning lab implementation
 * @req     MAT-REQ-010, MAT-REQ-011, MAT-REQ-034
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_secure_commissioning_lab.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <string.h>

static matter_cert_bundle_t s_lab_certs = {
    .device_cert_pem = "-----BEGIN CERTIFICATE-----\nDEVICE-LAB\n-----END CERTIFICATE-----",
    .device_key_pem  = "-----BEGIN EC PRIVATE KEY-----\nKEY-LAB\n-----END EC PRIVATE KEY-----",
    .ca_cert_pem     = "-----BEGIN CERTIFICATE-----\nCA-LAB\n-----END CERTIFICATE-----"
};

mtt_status_t matter_secure_commissioning_lab_run(matter_secure_commission_result_t *result)
{
    matter_commission_config_t cfg;
    mtt_status_t st;

    if (result == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(result, 0, sizeof(*result));

    printf("\n=== Secure Commissioning Lab ===\n");

    st = matter_security_init(&s_lab_certs);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_commission_generate_payload(&result->payload, 0xFFF1U, 0x8001U);
    if (st != MTT_OK) {
        matter_diag_troubleshoot_commission();
        return st;
    }

    cfg.method          = MATTER_COMMISSION_QR_CODE;
    cfg.controller_addr = "localhost";
    cfg.timeout_ms      = 60000U;

    st = matter_commission_start(&cfg, &result->payload);
    if (st != MTT_OK) {
        matter_diag_troubleshoot_commission();
        return st;
    }

    st = matter_security_pase_establish(&result->pase, result->payload.setup_pin);
    if (st != MTT_OK) {
        (void)matter_commission_abort();
        return st;
    }
    printf("[OK] PASE session established (commissioning phase)\n");

    st = matter_security_case_establish(&result->case_session, &s_lab_certs);
    if (st != MTT_OK) {
        (void)matter_commission_abort();
        return st;
    }
    printf("[OK] CASE session established (operational phase)\n");

    st = matter_commission_complete();
    if (st != MTT_OK) {
        return st;
    }

    result->commissioned = true;
    printf("[OK] Secure commissioning complete\n");
    return MTT_OK;
}
