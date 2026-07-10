/**
 * @file    matter_sdk_layers.h
 * @brief   Matter SDK / CSA stack layer model for training labs
 * @details Maps Connected Standards Alliance (CSA) Matter architecture to
 *          firmware modules in this repository (data model, commissioning,
 *          interaction model, clusters).
 *
 * @req     MAT-REQ-003, MAT-REQ-004
 * @module  Module 1
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_SDK_LAYERS_H
#define MATTER_SDK_LAYERS_H

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_SDK_MAX_LAYERS 8U

/**
 * @struct matter_sdk_layer_t
 * @brief  One layer in the Matter software stack (training model)
 *
 * @field layer_index   Bottom-up index (0 = transport)
 * @field layer_name    Layer title
 * @field csa_spec_ref  CSA / Matter specification area
 * @field repo_module   Matching source folder in this training repo
 * @field description   Short lab explanation
 */
typedef struct {
    uint8_t     layer_index;
    const char *layer_name;
    const char *csa_spec_ref;
    const char *repo_module;
    const char *description;
} matter_sdk_layer_t;

/**
 * @brief   Retrieve the static Matter SDK layer table
 *
 * @param[out] count  Number of layers returned
 *
 * @return  Pointer to static array (do not free)
 *
 * @caller  module1_lab_main.c :: main()
 */
const matter_sdk_layer_t *matter_sdk_get_layers(size_t *count);

/**
 * @brief   Print Matter SDK layer stack with repo cross-references
 *
 * @caller  module1_lab_main.c :: main()
 */
void matter_sdk_print_stack(void);

/**
 * @brief   Print CSA ecosystem overview (members, certification, IP goal)
 *
 * @caller  module1_lab_main.c :: main()
 */
void matter_sdk_print_csa_ecosystem(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SDK_LAYERS_H */
