/**
 * @file    matter_cluster_custom.h
 * @brief   Custom Matter cluster for training lab extensions
 * @req     MAT-REQ-015
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_CLUSTER_CUSTOM_H
#define MATTER_CLUSTER_CUSTOM_H

#include "matter/matter_data_model.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_CUSTOM_ATTR_TRAINING_COUNTER  0x00000001U
#define MATTER_CUSTOM_CMD_RESET_COUNTER      0x00000001U
#define MATTER_CUSTOM_EVT_COUNTER_ROLLOVER   0x00000001U

mtt_status_t matter_cluster_custom_create(matter_cluster_t *cluster);
mtt_status_t matter_cluster_custom_increment(matter_cluster_t *cluster);
mtt_status_t matter_cluster_custom_handle_command(matter_cluster_t *cluster,
                                                  matter_command_id_t cmd);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_CLUSTER_CUSTOM_H */
