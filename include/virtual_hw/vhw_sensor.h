/**
 * @file    vhw_sensor.h
 * @brief   Virtual sensor API for Matter sensor cluster integration
 * @req     MAT-REQ-017
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef VHW_SENSOR_H
#define VHW_SENSOR_H

#include "virtual_hw/vhw_types.h"
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t vhw_sensor_init(const vhw_cloud_config_t *cloud_cfg);
mtt_status_t vhw_sensor_deinit(void);
mtt_status_t vhw_sensor_read(vhw_sensor_type_t type, vhw_sensor_reading_t *reading);
mtt_status_t vhw_sensor_subscribe(vhw_sensor_type_t type, uint32_t interval_ms);

#ifdef __cplusplus
}
#endif

#endif /* VHW_SENSOR_H */
