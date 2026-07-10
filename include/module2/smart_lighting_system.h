/**
 * @file    smart_lighting_system.h
 * @brief   Matter Smart Lighting System — architecture design API
 * @details Hands-on lab: design Node/Endpoint/Cluster hierarchy for a
 *          dimmable Matter-enabled smart bulb (virtual ESP32 or physical).
 *
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-014
 * @module  Module 2
 * @caller  module2_lab_main.c, test_module2_smart_lighting.c
 * @callee  matter_data_model.c, matter_cluster_std.c, matter_interaction.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef SMART_LIGHTING_SYSTEM_H
#define SMART_LIGHTING_SYSTEM_H

#include "matter/matter_data_model.h"
#include "module2/matter_architecture_types.h"

#ifdef __cplusplus
extern "C" {
#endif

#define SMART_LIGHT_NODE_ID_DEFAULT    0xAABBCCDD00112233ULL
#define SMART_LIGHT_ENDPOINT_ID        1U
#define SMART_LIGHT_MAX_CLUSTERS       4U

/**
 * @struct smart_lighting_system_t
 * @brief  Complete Matter smart lighting product model (training)
 *
 * @field node           Root Matter node (one per physical/virtual device)
 * @field endpoint       Primary lighting endpoint
 * @field clusters       On/Off, Level Control, (+ optional temp/custom)
 * @field cluster_count  Active clusters on endpoint
 * @field device_type    CSA device type ID (e.g. dimmable light 0x0101)
 * @field transport      Selected operational transport layer
 */
typedef struct {
    matter_node_t              node;
    matter_endpoint_t          endpoint;
    matter_cluster_t           clusters[SMART_LIGHT_MAX_CLUSTERS];
    size_t                     cluster_count;
    uint16_t                   device_type;
    matter_transport_layer_t   transport;
} smart_lighting_system_t;

/**
 * @brief   Design and initialize a Matter Smart Lighting System
 *
 * @details Creates node, endpoint 1 (dimmable light), On/Off + Level clusters.
 *          Caller may pass transport from matter_transport_select().
 *
 * @param[out] sys         System container to populate
 * @param[in]  node_id     64-bit Matter node identifier
 * @param[in]  transport   Operational transport (Thread / Wi-Fi / Ethernet)
 *
 * @return  MTT_OK on success
 *
 * @caller  module2_lab_main.c :: main()
 */
mtt_status_t smart_lighting_system_design(smart_lighting_system_t *sys,
                                            uint64_t node_id,
                                            matter_transport_layer_t transport);

/**
 * @brief   Set light brightness via Level Control attribute (0–254)
 *
 * @param[in,out] sys    Smart lighting system
 * @param[in]     level  Matter level (0 = off, 254 = full)
 *
 * @return  MTT_OK on success
 *
 * @caller  module2_lab_main.c, test_module2_smart_lighting.c
 * @callee  matter_attribute_set(), matter_interaction_invoke_command()
 */
mtt_status_t smart_lighting_set_level(smart_lighting_system_t *sys, uint8_t level);

/**
 * @brief   Turn light on/off via On/Off cluster command
 *
 * @param[in,out] sys  Smart lighting system
 * @param[in]     on   true = On, false = Off
 *
 * @return  MTT_OK on success
 */
mtt_status_t smart_lighting_set_on_off(smart_lighting_system_t *sys, bool on);

/**
 * @brief   Print cluster hierarchy tree for architecture walkthrough
 *
 * @param[in] sys  Populated smart lighting system
 *
 * @caller  module2_lab_main.c :: main()
 */
void smart_lighting_print_hierarchy(const smart_lighting_system_t *sys);

/**
 * @brief   Identify and list Matter components on the smart light device
 *
 * @param[in] sys  Smart lighting system
 *
 * @return  Number of components enumerated
 *
 * @caller  module2_lab_main.c :: main()
 */
size_t smart_lighting_identify_components(const smart_lighting_system_t *sys);

#ifdef __cplusplus
}
#endif

#endif /* SMART_LIGHTING_SYSTEM_H */
