/**
 * @file    matter_transport_select.h
 * @brief   Matter transport layer selection for training device designs
 * @req     MAT-REQ-007, MAT-REQ-019
 * @module  Module 2
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_TRANSPORT_SELECT_H
#define MATTER_TRANSPORT_SELECT_H

#include "module2/matter_architecture_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief   Resolve transport enum to display name
 *
 * @param[in] layer  Transport layer
 *
 * @return  Static string
 */
const char *matter_transport_name(matter_transport_layer_t layer);

/**
 * @brief   Resolve device type ID to CSA name
 *
 * @param[in] device_type  16-bit device type
 *
 * @return  Static string
 */
const char *matter_device_type_name(uint16_t device_type);

/**
 * @brief   Recommend operational transport for a product profile
 *
 * @param[in]  profile  Product constraints
 * @param[out] choice    Recommended transports + rationale
 *
 * @return  MTT_OK on success
 *
 * @caller  module2_lab_main.c, test_module2_smart_lighting.c
 */
mtt_status_t matter_transport_select(const matter_transport_profile_t *profile,
                                     matter_transport_choice_t *choice);

/**
 * @brief   Print Matter transport layer architecture overview
 *
 * @caller  module2_lab_main.c :: main()
 */
void matter_transport_print_architecture(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_TRANSPORT_SELECT_H */
