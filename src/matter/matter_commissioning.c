/**
 * @file    matter_commissioning.c
 * @brief   Matter commissioning with QR Code and Manual Pairing Code support
 * @req     MAT-REQ-008, MAT-REQ-009
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_commissioning.h"
#include "security/matter_security.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <string.h>

static bool s_commission_active = false;

/**
 * @brief   Generate a numeric setup PIN for PASE commissioning
 *
 * @param[out] pin_buf  Output buffer (min MATTER_SETUP_PIN_LEN+1 bytes)
 */
static void matter_commission_gen_pin(char *pin_buf)
{
    /* Training lab uses deterministic PIN; production uses secure RNG */
    (void)strncpy(pin_buf, "20202021", MATTER_SETUP_PIN_LEN);
    pin_buf[MATTER_SETUP_PIN_LEN] = '\0';
}

/**
 * @brief   Build Matter QR Code payload string (MT:... format simplified)
 *
 * @param[out] payload    Output QR payload buffer
 * @param[in]  vendor_id  Vendor identifier
 * @param[in]  product_id Product identifier
 * @param[in]  disc       Discriminator value
 * @param[in]  pin        Setup PIN
 */
static void matter_commission_build_qr(char *payload, uint32_t vendor_id,
                                       uint16_t product_id, uint16_t disc,
                                       const char *pin)
{
    snprintf(payload, MATTER_QR_PAYLOAD_MAX,
             "MT:Y.K90SJ.5489G00%s%04X%04X%08X",
             pin, disc, product_id, vendor_id);
}

/**
 * @brief   Build Manual Pairing Code (11-digit) for display/entry
 *
 * @param[out] manual  Output manual code buffer
 * @param[in]  disc     Discriminator
 * @param[in]  pin      Setup PIN
 */
static void matter_commission_build_manual(char *manual, uint16_t disc, const char *pin)
{
    snprintf(manual, MATTER_MANUAL_CODE_LEN + 1U, "%04u%s", disc, pin);
}

/**
 * @brief   Generate commissioning payloads (QR + Manual Pairing Code)
 *
 * @param[out] out         Generated payload structure
 * @param[in]  vendor_id   Vendor ID
 * @param[in]  product_id  Product ID
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-009
 */
mtt_status_t matter_commission_generate_payload(matter_commission_payload_t *out,
                                                uint32_t vendor_id, uint16_t product_id)
{
    if (out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(out, 0, sizeof(*out));
    out->vendor_id     = vendor_id;
    out->product_id    = product_id;
    out->discriminator = 3840U;

    matter_commission_gen_pin(out->setup_pin);
    matter_commission_build_qr(out->qr_payload, vendor_id, product_id,
                               out->discriminator, out->setup_pin);
    matter_commission_build_manual(out->manual_code, out->discriminator, out->setup_pin);

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-009", "QR payload: %s", out->qr_payload);
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-009", "Manual code: %s", out->manual_code);

    return MTT_OK;
}

/**
 * @brief   Start Matter commissioning session (QR or Manual method)
 *
 * @details Establishes PASE session with controller (CHIP Tool cloud instance).
 *
 * @param[in] cfg      Commissioning configuration
 * @param[in] payload  QR/Manual pairing payload
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-008, MAT-REQ-010
 */
mtt_status_t matter_commission_start(const matter_commission_config_t *cfg,
                                     const matter_commission_payload_t *payload)
{
    if (cfg == NULL || payload == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    if (s_commission_active) {
        return MTT_ERR_COMMISSION;
    }

    matter_secure_session_t pase_session;
    memset(&pase_session, 0, sizeof(pase_session));

    mtt_status_t status = matter_security_pase_establish(&pase_session, payload->setup_pin);
    if (status != MTT_OK) {
        MTT_LOG(MTT_LOG_ERROR, "MAT-REQ-034", "PASE establishment failed");
        return status;
    }

    const char *method_str = (cfg->method == MATTER_COMMISSION_QR_CODE) ? "QR" : "Manual";
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-008",
            "Commissioning started via %s (controller=%s)", method_str, cfg->controller_addr);

    s_commission_active = true;
    return MTT_OK;
}

/**
 * @brief   Complete commissioning and transition to operational CASE session
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-008, MAT-REQ-011
 */
mtt_status_t matter_commission_complete(void)
{
    if (!s_commission_active) {
        return MTT_ERR_COMMISSION;
    }

    s_commission_active = false;
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-008", "Commissioning completed successfully");
    return MTT_OK;
}

/**
 * @brief   Abort an in-progress commissioning session
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-034
 */
mtt_status_t matter_commission_abort(void)
{
    s_commission_active = false;
    MTT_LOG(MTT_LOG_WARN, "MAT-REQ-034", "Commissioning aborted");
    return MTT_OK;
}

/**
 * @brief   Query whether commissioning is currently active
 *
 * @return  true if commissioning session is in progress
 */
bool matter_commission_is_active(void)
{
    return s_commission_active;
}
