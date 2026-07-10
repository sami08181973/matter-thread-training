/**
 * @file    vhw_actuator.c
 * @brief   Virtual actuator control via Matter command mapping
 * @req     MAT-REQ-018
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "virtual_hw/vhw_actuator.h"
#include "virtual_hw/vhw_gpio.h"

#include <stdio.h>
#include <string.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_cloud_client.h"
#endif

static struct {
    bool                 initialized;
    float                setpoints[VHW_ACTUATOR_COUNT][VHW_SENSOR_CHANNEL_MAX];
} s_actuator;

/**
 * @brief   Initialize virtual actuator subsystem
 *
 * @param[in] cloud_cfg  Cloud simulator configuration (shared transport)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-018
 */
mtt_status_t vhw_actuator_init(const vhw_cloud_config_t *cloud_cfg)
{
    if (cloud_cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    (void)cloud_cfg;
    memset(&s_actuator, 0, sizeof(s_actuator));
    s_actuator.initialized = true;
    return MTT_OK;
}

/**
 * @brief   Deinitialize virtual actuator subsystem
 *
 * @return  MTT_OK always
 *
 * @req     MAT-REQ-018
 */
mtt_status_t vhw_actuator_deinit(void)
{
    s_actuator.initialized = false;
    return MTT_OK;
}

/**
 * @brief   Execute actuator command received from Matter cluster handler
 *
 * @details Maps relay/dimmer commands to virtual GPIO writes for cloud lab.
 *
 * @param[in] cmd  Actuator command with type, channel, and setpoint
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-018
 */
mtt_status_t vhw_actuator_execute(const vhw_actuator_cmd_t *cmd)
{
    if (!s_actuator.initialized || cmd == NULL || cmd->type >= VHW_ACTUATOR_COUNT) {
        return MTT_ERR_INVALID_ARG;
    }

    if (cmd->channel >= VHW_SENSOR_CHANNEL_MAX) {
        return MTT_ERR_INVALID_ARG;
    }

    s_actuator.setpoints[cmd->type][cmd->channel] = cmd->setpoint;

#ifdef MTT_ENABLE_CLOUD_HTTP
    if (vhw_cloud_client_is_connected()) {
        (void)vhw_cloud_client_actuator_execute(cmd);
    }
#endif

    /*
     * Block: Matter command → virtual hardware mapping
     * ---------------------------------------------------
     * Relay actuators drive GPIO; dimmer uses PWM simulation in cloud backend.
     */
    if (cmd->type == VHW_ACTUATOR_RELAY) {
        bool on = (cmd->setpoint >= 0.5f);
        mtt_status_t gpio_status = vhw_gpio_write(cmd->channel, on);
        if (gpio_status != MTT_OK) {
            return gpio_status;
        }
    }

    printf("[VHW-ACTUATOR] type=%d ch=%u setpoint=%.2f\n",
           (int)cmd->type, cmd->channel, cmd->setpoint);
    return MTT_OK;
}

/**
 * @brief   Query current actuator setpoint state
 *
 * @param[in]  type      Actuator type
 * @param[in]  channel   Actuator channel index
 * @param[out] setpoint  Current setpoint (0.0–1.0)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-018
 */
mtt_status_t vhw_actuator_get_state(vhw_actuator_type_t type, uint8_t channel, float *setpoint)
{
    if (!s_actuator.initialized || setpoint == NULL ||
        type >= VHW_ACTUATOR_COUNT || channel >= VHW_SENSOR_CHANNEL_MAX) {
        return MTT_ERR_INVALID_ARG;
    }

    *setpoint = s_actuator.setpoints[type][channel];
    return MTT_OK;
}
