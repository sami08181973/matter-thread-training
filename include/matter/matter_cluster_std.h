/**
 * @file    matter_cluster_std.h
 * @brief   Standard Matter cluster implementations (On/Off, Level, Temperature)
 * @req     MAT-REQ-014
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_CLUSTER_STD_H
#define MATTER_CLUSTER_STD_H

#include "matter/matter_data_model.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_CMD_ON_OFF_TOGGLE   0x0002U
#define MATTER_CMD_ON_OFF_OFF      0x0000U
#define MATTER_CMD_ON_OFF_ON       0x0001U

mtt_status_t matter_cluster_on_off_create(matter_cluster_t *cluster);
mtt_status_t matter_cluster_on_off_handle_command(matter_cluster_t *cluster,
                                                  matter_command_id_t cmd);
mtt_status_t matter_cluster_level_control_create(matter_cluster_t *cluster);
mtt_status_t matter_cluster_temp_measurement_create(matter_cluster_t *cluster);
mtt_status_t matter_cluster_temp_measurement_update(matter_cluster_t *cluster, int16_t temp_centi);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_CLUSTER_STD_H */
