/**
 * @file    matter_data_model.c
 * @brief   Matter data model implementation
 * @req     MAT-REQ-005, MAT-REQ-006
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_data_model.h"

#include <string.h>

/**
 * @brief   Initialize a Matter Node with a unique 64-bit identifier
 *
 * @param[out] node     Node structure to initialize
 * @param[in]  node_id  64-bit Matter node identifier
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-005
 */
mtt_status_t matter_node_init(matter_node_t *node, uint64_t node_id)
{
    if (node == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(node, 0, sizeof(*node));
    node->node_id = node_id;
    return MTT_OK;
}

/**
 * @brief   Register an Endpoint on the Matter Node
 *
 * @param[in,out] node  Target node
 * @param[in]     ep    Endpoint to add (must have unique endpoint ID)
 *
 * @return  MTT_OK on success
 * @return  MTT_ERR_INVALID_ARG if endpoint table is full
 *
 * @req     MAT-REQ-005
 */
mtt_status_t matter_node_add_endpoint(matter_node_t *node, matter_endpoint_t *ep)
{
    if (node == NULL || ep == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    if (node->endpoint_count >= MATTER_MAX_ENDPOINTS) {
        return MTT_ERR_INVALID_ARG;
    }

    node->endpoints[node->endpoint_count++] = ep;
    return MTT_OK;
}

/**
 * @brief   Locate a Cluster within a Node/Endpoint hierarchy
 *
 * @param[in]  node        Matter node
 * @param[in]  ep_id       Endpoint identifier
 * @param[in]  cluster_id  Cluster identifier
 * @param[out] out         Pointer to matching cluster (not copied)
 *
 * @return  MTT_OK if found
 * @return  MTT_ERR_CLUSTER if not found
 *
 * @req     MAT-REQ-005, MAT-REQ-006
 */
mtt_status_t matter_node_find_cluster(matter_node_t *node, matter_endpoint_id_t ep_id,
                                      matter_cluster_id_t cluster_id, matter_cluster_t **out)
{
    if (node == NULL || out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t e = 0U; e < node->endpoint_count; ++e) {
        matter_endpoint_t *ep = node->endpoints[e];
        if (ep == NULL || ep->id != ep_id) {
            continue;
        }
        for (size_t c = 0U; c < ep->cluster_count; ++c) {
            if (ep->clusters[c].id == cluster_id) {
                *out = &ep->clusters[c];
                return MTT_OK;
            }
        }
    }

    return MTT_ERR_CLUSTER;
}

/**
 * @brief   Set an Attribute value with type checking
 *
 * @param[in,out] attr   Target attribute
 * @param[in]     value  Pointer to value matching attr->type
 * @param[in]     type   Expected attribute type
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-006
 */
mtt_status_t matter_attribute_set(matter_attribute_t *attr, const void *value, matter_attr_type_t type)
{
    if (attr == NULL || value == NULL || attr->type != type) {
        return MTT_ERR_INVALID_ARG;
    }

    switch (type) {
    case MATTER_ATTR_TYPE_BOOL:   attr->value.b  = *(const bool *)value; break;
    case MATTER_ATTR_TYPE_UINT8:  attr->value.u8  = *(const uint8_t *)value; break;
    case MATTER_ATTR_TYPE_UINT16: attr->value.u16 = *(const uint16_t *)value; break;
    case MATTER_ATTR_TYPE_UINT32: attr->value.u32 = *(const uint32_t *)value; break;
    case MATTER_ATTR_TYPE_INT16:  attr->value.i16 = *(const int16_t *)value; break;
    case MATTER_ATTR_TYPE_FLOAT:  attr->value.f   = *(const float *)value; break;
    default: return MTT_ERR_INVALID_ARG;
    }

    return MTT_OK;
}

/**
 * @brief   Read an Attribute value into caller buffer
 *
 * @param[in]  attr   Source attribute
 * @param[out] value  Output buffer sized for attr->type
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-006
 */
mtt_status_t matter_attribute_get(const matter_attribute_t *attr, void *value)
{
    if (attr == NULL || value == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    switch (attr->type) {
    case MATTER_ATTR_TYPE_BOOL:   *(bool *)value    = attr->value.b; break;
    case MATTER_ATTR_TYPE_UINT8:  *(uint8_t *)value = attr->value.u8; break;
    case MATTER_ATTR_TYPE_UINT16: *(uint16_t *)value = attr->value.u16; break;
    case MATTER_ATTR_TYPE_UINT32: *(uint32_t *)value = attr->value.u32; break;
    case MATTER_ATTR_TYPE_INT16:  *(int16_t *)value = attr->value.i16; break;
    case MATTER_ATTR_TYPE_FLOAT:  *(float *)value   = attr->value.f; break;
    default: return MTT_ERR_INVALID_ARG;
    }

    return MTT_OK;
}
