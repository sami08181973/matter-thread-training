/**
 * @file    matter_pairing_flow.h
 * @brief   Matter commissioning workflow — discovery, QR/Manual, PASE, CASE
 * @details Orchestrates secure commissioning of a Matter device into an ecosystem
 *          using CHIP Tool, mobile controller, or cloud virtual hardware.
 *
 * @req     MAT-REQ-008, MAT-REQ-009, MAT-REQ-010, MAT-REQ-011, MAT-REQ-034
 * @module  Module 3
 * @caller  module3_lab_main.c, test_module3_commissioning.c
 * @callee  matter_commissioning.c, matter_security.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_PAIRING_FLOW_H
#define MATTER_PAIRING_FLOW_H

#include "module3/matter_commissioning_types.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_pairing_security_init(void);
mtt_status_t matter_pairing_discover_device(uint16_t discriminator,
                                            matter_discovered_device_t *out);
mtt_status_t matter_pairing_flow_commission_qr(const matter_pairing_config_t *cfg,
                                               matter_pairing_result_t *result);
mtt_status_t matter_pairing_flow_commission_manual(const matter_pairing_config_t *cfg,
                                                    matter_pairing_result_t *result);
void matter_pairing_print_result(const matter_pairing_result_t *result);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_PAIRING_FLOW_H */
