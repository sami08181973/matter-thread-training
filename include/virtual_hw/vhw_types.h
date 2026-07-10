/**
 * @file    vhw_types.h
 * @brief   Type definitions for cloud-hosted virtual hardware peripherals
 * @details Abstracts GPIO, sensors, and actuators behind a network-facing
 *          simulator API. Participants develop against the same interfaces
 *          used on ESP32 (TOOL-016) and nRF52840 (TOOL-017) targets.
 *
 * @req     MAT-REQ-016, MAT-REQ-017, MAT-REQ-018
 * @tool    TOOL-014, TOOL-016, TOOL-017, TOOL-020
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef VHW_TYPES_H
#define VHW_TYPES_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Maximum virtual GPIO pins exposed by the cloud simulator */
#define VHW_GPIO_PIN_MAX        32U

/** Maximum sensor channels per virtual device */
#define VHW_SENSOR_CHANNEL_MAX  8U

/** Cloud simulator WebSocket/REST endpoint default port */
#define VHW_CLOUD_SIM_PORT      8765U

/** Virtual hardware connection states */
typedef enum {
    VHW_STATE_DISCONNECTED = 0,
    VHW_STATE_CONNECTING,
    VHW_STATE_CONNECTED,
    VHW_STATE_ERROR
} vhw_conn_state_t;

/** GPIO direction and pull configuration */
typedef enum {
    VHW_GPIO_DIR_INPUT  = 0,
    VHW_GPIO_DIR_OUTPUT = 1
} vhw_gpio_dir_t;

typedef enum {
    VHW_GPIO_PULL_NONE = 0,
    VHW_GPIO_PULL_UP,
    VHW_GPIO_PULL_DOWN
} vhw_gpio_pull_t;

/** Supported virtual sensor types for Matter cluster mapping */
typedef enum {
    VHW_SENSOR_TEMPERATURE = 0,
    VHW_SENSOR_HUMIDITY,
    VHW_SENSOR_OCCUPANCY,
    VHW_SENSOR_ILLUMINANCE,
    VHW_SENSOR_COUNT
} vhw_sensor_type_t;

/** Supported virtual actuator types */
typedef enum {
    VHW_ACTUATOR_RELAY = 0,
    VHW_ACTUATOR_DIMMER,
    VHW_ACTUATOR_LOCK,
    VHW_ACTUATOR_COUNT
} vhw_actuator_type_t;

/** GPIO pin configuration */
typedef struct {
    uint8_t         pin;
    vhw_gpio_dir_t  direction;
    vhw_gpio_pull_t pull;
    bool            initial_level;
} vhw_gpio_config_t;

/** Sensor reading returned from cloud simulator */
typedef struct {
    vhw_sensor_type_t type;
    float             value;
    uint32_t          timestamp_ms;
    bool              valid;
} vhw_sensor_reading_t;

/** Actuator command payload */
typedef struct {
    vhw_actuator_type_t type;
    uint8_t             channel;
    float               setpoint;   /**< 0.0–1.0 for dimmer, 0/1 for relay */
} vhw_actuator_cmd_t;

/** Cloud simulator endpoint configuration */
typedef struct {
    const char *host;       /**< e.g. "lab.matter-training.local" */
    uint16_t    port;       /**< VHW_CLOUD_SIM_PORT */
    const char *device_id;  /**< Unique virtual board identifier */
    uint32_t    timeout_ms;
} vhw_cloud_config_t;

#ifdef __cplusplus
}
#endif

#endif /* VHW_TYPES_H */
