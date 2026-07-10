/**
 * @file    matter_architecture_walkthrough.h
 * @brief   Matter architecture walkthrough and component identification API
 * @req     MAT-REQ-005, MAT-REQ-007
 * @module  Module 2
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_ARCHITECTURE_WALKTHROUGH_H
#define MATTER_ARCHITECTURE_WALKTHROUGH_H

#include "module2/matter_architecture_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief   Print full Matter data model hierarchy explanation
 *
 * @caller  module2_lab_main.c :: main()
 */
void matter_architecture_print_data_model(void);

/**
 * @brief   Print attribute model (types, read/write/subscribe)
 *
 * @caller  module2_lab_main.c :: main()
 */
void matter_architecture_print_attribute_model(void);

/**
 * @brief   Get static component catalog for smart lighting (GUI export)
 *
 * @param[out] count  Entry count
 *
 * @return  Static array of component descriptors
 */
const matter_component_desc_t *matter_architecture_get_catalog(size_t *count);

/**
 * @brief   Print component identification exercise checklist
 *
 * @caller  module2_lab_main.c :: main()
 */
void matter_architecture_print_component_checklist(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_ARCHITECTURE_WALKTHROUGH_H */
