/**
 * @file    matter_commissioning.h
 * @brief   Matter device commissioning (QR Code and Manual Pairing Code)
 * @req     MAT-REQ-008, MAT-REQ-009
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_COMMISSIONING_H
#define MATTER_COMMISSIONING_H

#include <stdint.h>
#include <stddef.h>
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_SETUP_PIN_LEN       8U
#define MATTER_DISCRIMINATOR_MAX     4095U
#define MATTER_QR_PAYLOAD_MAX      256U
#define MATTER_MANUAL_CODE_LEN      11U

typedef enum {
    MATTER_COMMISSION_QR_CODE    = 0,
    MATTER_COMMISSION_MANUAL_CODE
} matter_commission_method_t;

typedef struct {
    uint32_t vendor_id;
    uint16_t product_id;
    uint16_t discriminator;
    char     setup_pin[MATTER_SETUP_PIN_LEN + 1U];
    char     qr_payload[MATTER_QR_PAYLOAD_MAX];
    char     manual_code[MATTER_MANUAL_CODE_LEN + 1U];
} matter_commission_payload_t;

typedef struct {
    matter_commission_method_t method;
    const char                *controller_addr;  /**< Cloud CHIP Tool endpoint */
    uint32_t                   timeout_ms;
} matter_commission_config_t;

mtt_status_t matter_commission_generate_payload(matter_commission_payload_t *out,
                                                uint32_t vendor_id, uint16_t product_id);
mtt_status_t matter_commission_start(const matter_commission_config_t *cfg,
                                     const matter_commission_payload_t *payload);
mtt_status_t matter_commission_complete(void);
mtt_status_t matter_commission_abort(void);
bool         matter_commission_is_active(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_COMMISSIONING_H */
