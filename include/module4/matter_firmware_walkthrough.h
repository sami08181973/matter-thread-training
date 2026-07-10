/**
 * @file    matter_firmware_walkthrough.h
 * @brief   Matter SDK structure and firmware component walkthrough
 * @req     MAT-REQ-003, MAT-REQ-012, MAT-REQ-013
 * @module  Module 4
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_FIRMWARE_WALKTHROUGH_H
#define MATTER_FIRMWARE_WALKTHROUGH_H

#include "module4/matter_embedded_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void matter_firmware_print_sdk_structure(void);
void matter_firmware_print_components(void);
void matter_firmware_print_build_process(void);
const matter_firmware_component_desc_t *matter_firmware_get_component_table(size_t *count);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_FIRMWARE_WALKTHROUGH_H */
