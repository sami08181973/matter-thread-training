/**
 * @file    matter_interaction.c
 * @brief   Matter Interaction Model dispatcher
 * @req     MAT-REQ-007
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "matter/matter_interaction.h"
#include "matter/matter_cluster_std.h"
#include "matter/matter_cluster_custom.h"
#include "diagnostics/matter_diagnostics.h"

#include <string.h>

static mtt_status_t matter_interaction_find_attribute(matter_cluster_t *cluster,
                                                    matter_attribute_id_t attr_id,
                                                    matter_attribute_t **out)
{
    if (cluster == NULL || out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t i = 0U; i < cluster->attr_count; ++i) {
        if (cluster->attributes[i].id == attr_id) {
            *out = &cluster->attributes[i];
            return MTT_OK;
        }
    }

    return MTT_ERR_CLUSTER;
}

/**
 * @brief   Dispatch a Matter interaction request to the data model
 *
 * @param[in]  node  Target Matter node
 * @param[in]  req   Interaction request (Read/Write/Invoke/Subscribe)
 * @param[in]  cb    Optional completion callback
 * @param[in]  user_ctx  User context passed to callback
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-007
 */
mtt_status_t matter_interaction_dispatch(matter_node_t *node,
                                         const matter_interaction_request_t *req,
                                         matter_interaction_cb_t cb, void *user_ctx)
{
    if (node == NULL || req == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    mtt_status_t status = MTT_OK;
    matter_cluster_t *cluster = NULL;

    status = matter_node_find_cluster(node, req->endpoint_id, req->cluster_id, &cluster);
    if (status != MTT_OK) {
        if (cb != NULL) {
            cb(req, status, user_ctx);
        }
        return status;
    }

    /*
     * Block: Interaction Model actions
     * --------------------------------
     * Read/Write operate on Attributes; Invoke operates on Commands;
     * Subscribe establishes a reporting interval for attribute changes.
     */
    switch (req->action) {
    case MATTER_ACTION_READ: {
        matter_attribute_t *attr = NULL;
        MTT_LOG(MTT_LOG_DEBUG, "MAT-REQ-007", "Read ep=0x%04X cluster=0x%04X attr=0x%08X",
                req->endpoint_id, req->cluster_id, req->attribute_id);
        status = matter_interaction_find_attribute(cluster, req->attribute_id, &attr);
        if (status == MTT_OK && req->payload != NULL && attr != NULL) {
            status = matter_attribute_get(attr, req->payload);
        }
        break;
    }
    case MATTER_ACTION_WRITE: {
        matter_attribute_t *attr = NULL;
        MTT_LOG(MTT_LOG_DEBUG, "MAT-REQ-007", "Write ep=0x%04X cluster=0x%04X attr=0x%08X",
                req->endpoint_id, req->cluster_id, req->attribute_id);
        status = matter_interaction_find_attribute(cluster, req->attribute_id, &attr);
        if (status == MTT_OK && req->payload != NULL && attr != NULL) {
            status = matter_attribute_set(attr, req->payload, attr->type);
        }
        break;
    }
    case MATTER_ACTION_INVOKE:
        MTT_LOG(MTT_LOG_INFO, "MAT-REQ-007", "Invoke ep=0x%04X cluster=0x%04X cmd=0x%04X",
                req->endpoint_id, req->cluster_id, req->command_id);
        if (req->cluster_id == MATTER_CLUSTER_ID_ON_OFF) {
            status = matter_cluster_on_off_handle_command(cluster, req->command_id);
        } else if (req->cluster_id == MATTER_CLUSTER_ID_CUSTOM_TRAINING) {
            status = matter_cluster_custom_handle_command(cluster, req->command_id);
        } else {
            status = MTT_ERR_CLUSTER;
        }
        break;
    case MATTER_ACTION_SUBSCRIBE:
        MTT_LOG(MTT_LOG_DEBUG, "MAT-REQ-007", "Subscribe ep=0x%04X cluster=0x%04X",
                req->endpoint_id, req->cluster_id);
        break;
    default:
        status = MTT_ERR_INVALID_ARG;
        break;
    }

    if (cb != NULL) {
        cb(req, status, user_ctx);
    }

    return status;
}

/**
 * @brief   Read a cluster attribute via the Interaction Model
 *
 * @param[in]  node     Matter node
 * @param[in]  ep       Endpoint ID
 * @param[in]  cluster  Cluster ID
 * @param[in]  attr     Attribute ID
 * @param[out] out_value Output buffer
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-007
 */
mtt_status_t matter_interaction_read_attribute(matter_node_t *node,
                                               matter_endpoint_id_t ep,
                                               matter_cluster_id_t cluster,
                                               matter_attribute_id_t attr,
                                               void *out_value)
{
    matter_interaction_request_t req;
    memset(&req, 0, sizeof(req));
    req.action        = MATTER_ACTION_READ;
    req.endpoint_id   = ep;
    req.cluster_id    = cluster;
    req.attribute_id  = attr;
    req.payload       = out_value;

    return matter_interaction_dispatch(node, &req, NULL, NULL);
}

/**
 * @brief   Invoke a cluster command via the Interaction Model
 *
 * @param[in] node     Matter node
 * @param[in] ep       Endpoint ID
 * @param[in] cluster  Cluster ID
 * @param[in] cmd      Command ID
 * @param[in] args     Command arguments
 * @param[in] args_len Argument length
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-007, MAT-REQ-018
 */
mtt_status_t matter_interaction_invoke_command(matter_node_t *node,
                                               matter_endpoint_id_t ep,
                                               matter_cluster_id_t cluster,
                                               matter_command_id_t cmd,
                                               const void *args, size_t args_len)
{
    matter_interaction_request_t req;
    memset(&req, 0, sizeof(req));
    req.action       = MATTER_ACTION_INVOKE;
    req.endpoint_id  = ep;
    req.cluster_id   = cluster;
    req.command_id   = cmd;
    req.payload      = (void *)args;
    req.payload_len  = args_len;

    return matter_interaction_dispatch(node, &req, NULL, NULL);
}
