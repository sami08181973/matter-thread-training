/**
 * @file    matter_pairing_flow.c
 * @brief   Matter commissioning workflow implementation
 * @req     MAT-REQ-008, MAT-REQ-009, MAT-REQ-010, MAT-REQ-011, MAT-REQ-034
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module3/matter_pairing_flow.h"

#include "matter/matter_commissioning.h"
#include "security/matter_security.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <string.h>

static matter_cert_bundle_t s_training_certs = {
    .device_cert_pem = "-----BEGIN CERTIFICATE-----\nSMART_PLUG\n-----END CERTIFICATE-----",
    .device_key_pem  = "-----BEGIN EC PRIVATE KEY-----\nKEY\n-----END EC PRIVATE KEY-----",
    .ca_cert_pem     = "-----BEGIN CERTIFICATE-----\nCA\n-----END CERTIFICATE-----"
};

mtt_status_t matter_pairing_security_init(void)
{
    return matter_security_init(&s_training_certs);
}

mtt_status_t matter_pairing_discover_device(uint16_t discriminator,
                                            matter_discovered_device_t *out)
{
    if (out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(out, 0, sizeof(*out));
    out->discriminator       = discriminator;
    out->vendor_id           = SMART_PLUG_VENDOR_ID_DEFAULT;
    out->product_id          = SMART_PLUG_PRODUCT_ID_DEFAULT;
    out->commissioning_open  = true;
    (void)strncpy(out->device_name, "MTT-SmartPlug", sizeof(out->device_name) - 1U);

    printf("[M3] BLE discovery: device '%s' disc=%u commissioning=open\n",
           out->device_name, (unsigned)discriminator);
    return MTT_OK;
}

static mtt_status_t matter_pairing_run_commission(matter_commission_method_t method,
                                                  const matter_pairing_config_t *cfg,
                                                  matter_pairing_result_t *result)
{
    matter_discovered_device_t discovered;
    matter_commission_config_t comm_cfg;
    matter_cert_bundle_t peer;
    mtt_status_t st;

    if (cfg == NULL || result == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(result, 0, sizeof(*result));
    result->final_phase = MATTER_PHASE_BLE_DISCOVERY;

    st = matter_pairing_discover_device(3840U, &discovered);
    if (st != MTT_OK) {
        return st;
    }

    result->final_phase = MATTER_PHASE_QR_OR_MANUAL;
    st = matter_commission_generate_payload(&result->payload, cfg->vendor_id, cfg->product_id);
    if (st != MTT_OK) {
        matter_diag_troubleshoot_commission();
        return st;
    }

    comm_cfg.method          = method;
    comm_cfg.controller_addr = cfg->controller_addr;
    comm_cfg.timeout_ms      = cfg->timeout_ms;

    printf("[M3] Controller: %s @ %s\n",
           matter_controller_name(cfg->controller),
           cfg->controller_addr != NULL ? cfg->controller_addr : "local");

    result->final_phase = MATTER_PHASE_PASE_SESSION;
    st = matter_commission_start(&comm_cfg, &result->payload);
    if (st != MTT_OK) {
        matter_diag_troubleshoot_commission();
        return st;
    }

    st = matter_security_pase_establish(&result->pase_session, result->payload.setup_pin);
    if (st != MTT_OK) {
        (void)matter_commission_abort();
        matter_diag_troubleshoot_commission();
        return st;
    }

    result->final_phase = MATTER_PHASE_NETWORK_CONFIG;
    printf("[M3] Network provisioning (Thread/Wi-Fi credentials) — training stub OK\n");

    memset(&peer, 0, sizeof(peer));
    peer.device_cert_pem = s_training_certs.ca_cert_pem;
    peer.device_key_pem  = s_training_certs.device_key_pem;
    peer.ca_cert_pem     = s_training_certs.ca_cert_pem;

    result->final_phase = MATTER_PHASE_CASE_SESSION;
    st = matter_security_case_establish(&result->case_session, &peer);
    if (st != MTT_OK) {
        (void)matter_commission_abort();
        return st;
    }

    st = matter_commission_complete();
    if (st != MTT_OK) {
        return st;
    }

    result->final_phase   = MATTER_PHASE_OPERATIONAL;
    result->commissioned  = true;
    return MTT_OK;
}

mtt_status_t matter_pairing_flow_commission_qr(const matter_pairing_config_t *cfg,
                                               matter_pairing_result_t *result)
{
    return matter_pairing_run_commission(MATTER_COMMISSION_QR_CODE, cfg, result);
}

mtt_status_t matter_pairing_flow_commission_manual(const matter_pairing_config_t *cfg,
                                                    matter_pairing_result_t *result)
{
    return matter_pairing_run_commission(MATTER_COMMISSION_MANUAL_CODE, cfg, result);
}

void matter_pairing_print_result(const matter_pairing_result_t *result)
{
    if (result == NULL) {
        return;
    }

    printf("\n=== Commissioning Result ===\n");
    printf("  Phase      : %s\n", matter_commission_phase_name(result->final_phase));
    printf("  Commissioned: %s\n", result->commissioned ? "yes" : "no");
    printf("  QR Payload : %s\n", result->payload.qr_payload);
    printf("  Manual Code: %s\n", result->payload.manual_code);
    printf("  PASE       : %s\n", result->pase_session.established ? "established" : "none");
    printf("  CASE       : %s\n", result->case_session.established ? "established" : "none");
}
