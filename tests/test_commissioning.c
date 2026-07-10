/**
 * @file    test_commissioning.c
 * @brief   Unit tests for Matter commissioning (QR and Manual codes)
 * @req     MAT-REQ-008, MAT-REQ-009

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_commissioning.h"
#include "security/matter_security.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <assert.h>
#include <string.h>

int main(void)
{
    matter_diag_init(MTT_LOG_ERROR, NULL);

    matter_cert_bundle_t certs = {
        .device_cert_pem = "-----BEGIN CERTIFICATE-----\nT\n-----END CERTIFICATE-----",
        .device_key_pem  = "-----BEGIN EC PRIVATE KEY-----\nK\n-----END EC PRIVATE KEY-----",
        .ca_cert_pem     = "-----BEGIN CERTIFICATE-----\nC\n-----END CERTIFICATE-----"
    };
    assert(matter_security_init(&certs) == MTT_OK);

    matter_commission_payload_t payload;
    assert(matter_commission_generate_payload(&payload, 0xFFF1U, 0x8001U) == MTT_OK);
    assert(strlen(payload.qr_payload) > 0U);
    assert(strlen(payload.manual_code) > 0U);

    matter_commission_config_t cfg = {
        .method = MATTER_COMMISSION_QR_CODE,
        .controller_addr = "localhost",
        .timeout_ms = 30000U
    };
    assert(matter_commission_start(&cfg, &payload) == MTT_OK);
    assert(matter_commission_is_active());
    assert(matter_commission_complete() == MTT_OK);
    assert(!matter_commission_is_active());

    printf("[PASS] test_commissioning_qr_and_manual\n");
    return 0;
}
