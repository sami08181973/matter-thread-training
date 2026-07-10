/**
 * @file    vhw_sensor.c
 * @brief   Virtual sensor driver for cloud Matter sensor integration
 * @req     MAT-REQ-017
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "virtual_hw/vhw_sensor.h"

#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_cloud_client.h"
#endif

static struct {
    bool               initialized;
    vhw_cloud_config_t cloud_cfg;
    vhw_sensor_reading_t cache[VHW_SENSOR_CHANNEL_MAX];
} s_sensor;

/**
 * @brief   Fetch simulated sensor sample from cloud lab backend
 *
 * @param[in]  type     Sensor type identifier
 * @param[out] reading  Populated reading structure
 *
 * @return  MTT_OK on success
 */
static mtt_status_t vhw_sensor_fetch_cloud(vhw_sensor_type_t type, vhw_sensor_reading_t *reading)
{
    /*
     * Block: Cloud sensor simulation
     * ------------------------------
     * The training cloud returns deterministic or scripted values for lab
     * exercises. Replace with MQTT/REST polling in deployed environments.
     */
    static const float s_defaults[VHW_SENSOR_COUNT] = {
        22.5f,   /* Temperature °C */
        45.0f,   /* Humidity %RH */
        0.0f,    /* Occupancy (0=unoccupied) */
        350.0f   /* Illuminance lux */
    };

    reading->type         = type;
    reading->value        = (type < VHW_SENSOR_COUNT) ? s_defaults[type] : 0.0f;
    reading->timestamp_ms = (uint32_t)(time(NULL) * 1000U);
    reading->valid        = true;
    return MTT_OK;
}

/**
 * @brief   Initialize virtual sensor subsystem
 *
 * @param[in] cloud_cfg  Cloud simulator endpoint configuration
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-017
 */
mtt_status_t vhw_sensor_init(const vhw_cloud_config_t *cloud_cfg)
{
    if (cloud_cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(&s_sensor, 0, sizeof(s_sensor));
    s_sensor.cloud_cfg    = *cloud_cfg;
    s_sensor.initialized  = true;

    printf("[VHW-SENSOR] Initialized cloud sensor backend (device=%s)\n", cloud_cfg->device_id);
    return MTT_OK;
}

/**
 * @brief   Deinitialize virtual sensor subsystem
 *
 * @return  MTT_OK always
 *
 * @req     MAT-REQ-017
 */
mtt_status_t vhw_sensor_deinit(void)
{
    s_sensor.initialized = false;
    return MTT_OK;
}

/**
 * @brief   Read current value from a virtual sensor
 *
 * @param[in]  type     Sensor type to read
 * @param[out] reading  Output reading with timestamp
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-017
 */
mtt_status_t vhw_sensor_read(vhw_sensor_type_t type, vhw_sensor_reading_t *reading)
{
    if (!s_sensor.initialized || reading == NULL || type >= VHW_SENSOR_COUNT) {
        return MTT_ERR_INVALID_ARG;
    }

#ifdef MTT_ENABLE_CLOUD_HTTP
    if (vhw_cloud_client_is_connected()) {
        mtt_status_t cloud_status = vhw_cloud_client_sensor_read(type, reading);
        if (cloud_status == MTT_OK) {
            s_sensor.cache[type] = *reading;
            return MTT_OK;
        }
    }
#endif

    mtt_status_t status = vhw_sensor_fetch_cloud(type, reading);
    if (status == MTT_OK) {
        s_sensor.cache[type] = *reading;
    }
    return status;
}

/**
 * @brief   Subscribe to periodic sensor updates from cloud simulator
 *
 * @param[in] type         Sensor type
 * @param[in] interval_ms  Polling interval in milliseconds
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-017
 */
mtt_status_t vhw_sensor_subscribe(vhw_sensor_type_t type, uint32_t interval_ms)
{
    if (!s_sensor.initialized || type >= VHW_SENSOR_COUNT) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("[VHW-SENSOR] Subscribed type=%d interval=%u ms\n", (int)type, interval_ms);
    return MTT_OK;
}
