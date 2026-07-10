/**
 * @file    matter_data_model.h
 * @brief   Matter data model: Nodes, Endpoints, Clusters, Attributes, Commands, Events
 * @req     MAT-REQ-005, MAT-REQ-006
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_DATA_MODEL_H
#define MATTER_DATA_MODEL_H

#include <stdint.h>
#include <stddef.h>
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_CLUSTER_ID_ON_OFF           0x0006U
#define MATTER_CLUSTER_ID_LEVEL_CONTROL    0x0008U
#define MATTER_CLUSTER_ID_TEMP_MEASUREMENT 0x0402U
#define MATTER_CLUSTER_ID_CUSTOM_TRAINING  0xFFF1FC00U

#define MATTER_MAX_ENDPOINTS    8U
#define MATTER_MAX_CLUSTERS     16U
#define MATTER_MAX_ATTRIBUTES   32U
#define MATTER_ATTR_NAME_LEN    48U

typedef uint32_t matter_cluster_id_t;
typedef uint16_t matter_endpoint_id_t;
typedef uint32_t matter_attribute_id_t;
typedef uint16_t matter_command_id_t;
typedef uint16_t matter_event_id_t;

typedef enum {
    MATTER_ATTR_TYPE_BOOL   = 0,
    MATTER_ATTR_TYPE_UINT8,
    MATTER_ATTR_TYPE_UINT16,
    MATTER_ATTR_TYPE_UINT32,
    MATTER_ATTR_TYPE_INT16,
    MATTER_ATTR_TYPE_FLOAT,
    MATTER_ATTR_TYPE_STRING
} matter_attr_type_t;

typedef struct {
    matter_attribute_id_t id;
    matter_attr_type_t    type;
    char                  name[MATTER_ATTR_NAME_LEN];
    union {
        bool     b;
        uint8_t  u8;
        uint16_t u16;
        uint32_t u32;
        int16_t  i16;
        float    f;
    } value;
} matter_attribute_t;

typedef struct {
    matter_cluster_id_t   id;
    const char           *name;
    matter_attribute_t   *attributes;
    size_t                attr_count;
} matter_cluster_t;

typedef struct {
    matter_endpoint_id_t  id;
    uint16_t              device_type;
    matter_cluster_t     *clusters;
    size_t                cluster_count;
} matter_endpoint_t;

typedef struct {
    uint64_t              node_id;
    matter_endpoint_t    *endpoints[MATTER_MAX_ENDPOINTS];
    size_t                endpoint_count;
} matter_node_t;

mtt_status_t matter_node_init(matter_node_t *node, uint64_t node_id);
mtt_status_t matter_node_add_endpoint(matter_node_t *node, matter_endpoint_t *ep);
mtt_status_t matter_node_find_cluster(matter_node_t *node, matter_endpoint_id_t ep_id,
                                      matter_cluster_id_t cluster_id, matter_cluster_t **out);
mtt_status_t matter_attribute_set(matter_attribute_t *attr, const void *value, matter_attr_type_t type);
mtt_status_t matter_attribute_get(const matter_attribute_t *attr, void *value);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_DATA_MODEL_H */
