/**
 * @file    iot_ecosystem.h
 * @brief   Multi-vendor smart home ecosystem model and analysis API
 * @details Hands-on lab: register devices from multiple vendors, quantify
 *          interoperability gaps, and demonstrate how Matter unifies control.
 *
 * @req     MAT-REQ-001, MAT-REQ-004
 * @module  Module 1
 * @caller  module1_lab_main.c
 * @callee  protocol_compare.c, matter_sdk_layers.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef IOT_ECOSYSTEM_H
#define IOT_ECOSYSTEM_H

#include "module1/iot_connectivity_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief   Initialize an empty smart home ecosystem container
 *
 * @param[out] eco   Ecosystem structure to initialize
 * @param[in]  name  Display name (copied, max 63 chars + NUL)
 *
 * @return  MTT_OK on success
 *
 * @caller  module1_lab_main.c :: main()
 */
mtt_status_t iot_ecosystem_init(iot_ecosystem_t *eco, const char *name);

/**
 * @brief   Register a vendor device into the ecosystem model
 *
 * @param[in,out] eco     Target ecosystem
 * @param[in]     device  Device descriptor (deep-copied into devices[])
 *
 * @return  MTT_OK on success
 * @return  MTT_ERR_INVALID_ARG if table full or NULL pointer
 *
 * @caller  module1_lab_main.c :: module1_build_demo_ecosystem()
 * @callee  (none)
 */
mtt_status_t iot_ecosystem_add_device(iot_ecosystem_t *eco,
                                      const iot_vendor_device_t *device);

/**
 * @brief   Analyze interoperability across registered vendor devices
 *
 * @details Computes hub-lock fragmentation and Matter coverage. Called after
 *          all devices are registered to produce the lab scorecard.
 *
 * @param[in]  eco    Populated ecosystem
 * @param[out] score  Analysis result structure
 *
 * @return  MTT_OK on success
 *
 * @caller  module1_lab_main.c :: main()
 * @callee  iot_protocol_name() via protocol_compare.h
 */
mtt_status_t iot_ecosystem_analyze(const iot_ecosystem_t *eco,
                                   iot_interop_score_t *score);

/**
 * @brief   Print human-readable ecosystem inventory to stdout
 *
 * @param[in] eco  Ecosystem to display (GUI/console lab output)
 *
 * @caller  module1_lab_main.c :: main()
 */
void iot_ecosystem_print_inventory(const iot_ecosystem_t *eco);

#ifdef __cplusplus
}
#endif

#endif /* IOT_ECOSYSTEM_H */
