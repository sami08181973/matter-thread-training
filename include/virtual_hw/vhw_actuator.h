/**
 * @file    vhw_actuator.h
 * @brief   Virtual actuator API for Matter command-driven control
 * @req     MAT-REQ-018
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef VHW_ACTUATOR_H
#define VHW_ACTUATOR_H

#include "virtual_hw/vhw_types.h"
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t vhw_actuator_init(const vhw_cloud_config_t *cloud_cfg);
mtt_status_t vhw_actuator_deinit(void);
mtt_status_t vhw_actuator_execute(const vhw_actuator_cmd_t *cmd);
mtt_status_t vhw_actuator_get_state(vhw_actuator_type_t type, uint8_t channel, float *setpoint);

#ifdef __cplusplus
}
#endif

#endif /* VHW_ACTUATOR_H */
