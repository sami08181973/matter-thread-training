/**
 * @file    matter_interaction.h
 * @brief   Matter Interaction Model (Read, Write, Invoke, Subscribe)
 * @req     MAT-REQ-007
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_INTERACTION_H
#define MATTER_INTERACTION_H

#include "matter/matter_data_model.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MATTER_ACTION_READ      = 0,
    MATTER_ACTION_WRITE,
    MATTER_ACTION_INVOKE,
    MATTER_ACTION_SUBSCRIBE
} matter_action_t;

typedef struct {
    matter_action_t       action;
    matter_endpoint_id_t  endpoint_id;
    matter_cluster_id_t   cluster_id;
    matter_attribute_id_t attribute_id;
    matter_command_id_t   command_id;
    void                 *payload;
    size_t                payload_len;
} matter_interaction_request_t;

typedef void (*matter_interaction_cb_t)(const matter_interaction_request_t *req,
                                        mtt_status_t status, void *user_ctx);

mtt_status_t matter_interaction_dispatch(matter_node_t *node,
                                         const matter_interaction_request_t *req,
                                         matter_interaction_cb_t cb, void *user_ctx);
mtt_status_t matter_interaction_read_attribute(matter_node_t *node,
                                               matter_endpoint_id_t ep,
                                               matter_cluster_id_t cluster,
                                               matter_attribute_id_t attr,
                                               void *out_value);
mtt_status_t matter_interaction_invoke_command(matter_node_t *node,
                                               matter_endpoint_id_t ep,
                                               matter_cluster_id_t cluster,
                                               matter_command_id_t cmd,
                                               const void *args, size_t args_len);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_INTERACTION_H */
