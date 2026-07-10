/**
 * @file    vhw_cloud_client.h
 * @brief   HTTP client for AWS/GCP cloud virtual hardware simulator
 * @details REST transport to the FastAPI simulator service. Supports
 *          Google Cloud Run and AWS ECS/ALB endpoints via MTT_CLOUD_HOST.
 *
 * @req     MAT-REQ-016, MAT-REQ-017, MAT-REQ-018
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef VHW_CLOUD_CLIENT_H
#define VHW_CLOUD_CLIENT_H

#include "virtual_hw/vhw_types.h"
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define VHW_CLOUD_HTTP_PORT     8080U
#define VHW_CLOUD_HOST_MAX      256U
#define VHW_CLOUD_DEVICE_MAX    64U
#define VHW_CLOUD_RESPONSE_MAX  4096U

/** Active cloud connection parameters (from env or caller) */
typedef struct {
    char     host[VHW_CLOUD_HOST_MAX];
    uint16_t port;
    char     device_id[VHW_CLOUD_DEVICE_MAX];
    bool     use_tls;
    uint32_t timeout_ms;
} vhw_cloud_client_cfg_t;

mtt_status_t vhw_cloud_client_init(const vhw_cloud_client_cfg_t *cfg);
mtt_status_t vhw_cloud_client_deinit(void);
mtt_status_t vhw_cloud_client_health_check(void);
bool         vhw_cloud_client_is_connected(void);

mtt_status_t vhw_cloud_client_gpio_write(uint8_t pin, bool level, vhw_gpio_dir_t dir);
mtt_status_t vhw_cloud_client_gpio_read(uint8_t pin, bool *level);
mtt_status_t vhw_cloud_client_sensor_read(vhw_sensor_type_t type, vhw_sensor_reading_t *reading);
mtt_status_t vhw_cloud_client_actuator_execute(const vhw_actuator_cmd_t *cmd);

mtt_status_t vhw_cloud_client_load_env(vhw_cloud_client_cfg_t *cfg);

#ifdef __cplusplus
}
#endif

#endif /* VHW_CLOUD_CLIENT_H */
