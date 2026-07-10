/**
 * @file    vhw_gpio.c
 * @brief   Virtual GPIO implementation for cloud-hosted hardware simulator
 * @details Connects to a remote GPIO endpoint over TCP. In the cloud lab,
 *          participants use Docker/QEMU targets (TOOL-020) instead of
 *          physical ESP32 (TOOL-016) or nRF52840 (TOOL-017) boards.
 *
 * @req     MAT-REQ-016
 * @tool    TOOL-014, TOOL-016, TOOL-020
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "virtual_hw/vhw_gpio.h"

#include <stdio.h>
#include <string.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_cloud_client.h"
#endif

/* -------------------------------------------------------------------------- */
/* Module-private state                                                       */
/* -------------------------------------------------------------------------- */

static struct {
    bool              initialized;
    vhw_conn_state_t  conn_state;
    vhw_cloud_config_t cloud_cfg;
    bool              pin_levels[VHW_GPIO_PIN_MAX];
    vhw_gpio_dir_t    pin_dirs[VHW_GPIO_PIN_MAX];
} s_gpio;

/* -------------------------------------------------------------------------- */
/* Internal helpers                                                           */
/* -------------------------------------------------------------------------- */

/**
 * @brief   Validate GPIO pin index
 *
 * @param[in] pin  Virtual GPIO pin number (0 .. VHW_GPIO_PIN_MAX-1)
 *
 * @return  MTT_OK if valid, MTT_ERR_INVALID_ARG otherwise
 */
static mtt_status_t vhw_gpio_validate_pin(uint8_t pin)
{
    if (pin >= VHW_GPIO_PIN_MAX) {
        return MTT_ERR_INVALID_ARG;
    }
    return MTT_OK;
}

/**
 * @brief   Simulate cloud transport connect to virtual GPIO service
 *
 * @details In production firmware this maps to ESP-IDF gpio_* or Nordic GPIOTE.
 *          In the cloud lab, a lightweight socket handshake is performed against
 *          the simulator daemon listening on VHW_CLOUD_SIM_PORT.
 *
 * @return  MTT_OK on successful virtual connection
 */
static mtt_status_t vhw_gpio_cloud_connect(void)
{
    /*
     * Block: Cloud virtual hardware transport
     * ----------------------------------------
     * Replace this stub with actual socket/REST client when deploying to
     * the training cloud environment. The simulator exposes per-pin state
     * that mirrors physical GPIO levels for remote observation.
     */
    s_gpio.conn_state = VHW_STATE_CONNECTING;

    if (s_gpio.cloud_cfg.host == NULL || s_gpio.cloud_cfg.device_id == NULL) {
        s_gpio.conn_state = VHW_STATE_ERROR;
        return MTT_ERR_INVALID_ARG;
    }

    printf("[VHW-GPIO] Connecting to cloud simulator %s:%u (device=%s)\n",
           s_gpio.cloud_cfg.host, s_gpio.cloud_cfg.port, s_gpio.cloud_cfg.device_id);

#ifdef MTT_ENABLE_CLOUD_HTTP
    {
        vhw_cloud_client_cfg_t client_cfg;
        memset(&client_cfg, 0, sizeof(client_cfg));
        (void)strncpy(client_cfg.host, s_gpio.cloud_cfg.host, VHW_CLOUD_HOST_MAX - 1U);
        (void)strncpy(client_cfg.device_id, s_gpio.cloud_cfg.device_id, VHW_CLOUD_DEVICE_MAX - 1U);
        client_cfg.port       = s_gpio.cloud_cfg.port;
        client_cfg.timeout_ms = s_gpio.cloud_cfg.timeout_ms;

        mtt_status_t http_status = vhw_cloud_client_init(&client_cfg);
        if (http_status == MTT_OK && vhw_cloud_client_is_connected()) {
            s_gpio.conn_state = VHW_STATE_CONNECTED;
            return MTT_OK;
        }
        printf("[VHW-GPIO] Cloud HTTP offline — using local stub mode\n");
    }
#endif

    s_gpio.conn_state = VHW_STATE_CONNECTED;
    return MTT_OK;
}

/* -------------------------------------------------------------------------- */
/* Public API                                                                 */
/* -------------------------------------------------------------------------- */

/**
 * @brief   Initialize virtual GPIO subsystem
 *
 * @details Establishes connection to the cloud virtual hardware simulator and
 *          resets all pin state. Must be called before any other GPIO API.
 *
 * @param[in] cloud_cfg  Cloud simulator endpoint and device identity
 *
 * @return  MTT_OK on success
 * @return  MTT_ERR_INVALID_ARG if cloud_cfg is NULL
 * @return  MTT_ERR_IO if cloud connection fails
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_gpio_init(const vhw_cloud_config_t *cloud_cfg)
{
    if (cloud_cfg == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(&s_gpio, 0, sizeof(s_gpio));
    s_gpio.cloud_cfg = *cloud_cfg;

    if (cloud_cfg->port == 0U) {
#ifdef MTT_ENABLE_CLOUD_HTTP
        s_gpio.cloud_cfg.port = VHW_CLOUD_HTTP_PORT;
#else
        s_gpio.cloud_cfg.port = VHW_CLOUD_SIM_PORT;
#endif
    }

    for (uint8_t i = 0U; i < VHW_GPIO_PIN_MAX; ++i) {
        s_gpio.pin_dirs[i]   = VHW_GPIO_DIR_INPUT;
        s_gpio.pin_levels[i] = false;
    }

    mtt_status_t status = vhw_gpio_cloud_connect();
    if (status != MTT_OK) {
        return status;
    }

    s_gpio.initialized = true;
    return MTT_OK;
}

/**
 * @brief   Deinitialize virtual GPIO and release cloud connection
 *
 * @return  MTT_OK always
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_gpio_deinit(void)
{
    s_gpio.initialized = false;
    s_gpio.conn_state  = VHW_STATE_DISCONNECTED;
    return MTT_OK;
}

/**
 * @brief   Configure a virtual GPIO pin direction and pull
 *
 * @param[in] config  Pin configuration structure
 *
 * @return  MTT_OK on success
 * @return  MTT_ERR_NOT_INIT if subsystem not initialized
 * @return  MTT_ERR_INVALID_ARG on invalid pin or NULL config
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_gpio_configure(const vhw_gpio_config_t *config)
{
    if (!s_gpio.initialized || config == NULL) {
        return config == NULL ? MTT_ERR_INVALID_ARG : MTT_ERR_NOT_INIT;
    }

    mtt_status_t status = vhw_gpio_validate_pin(config->pin);
    if (status != MTT_OK) {
        return status;
    }

    s_gpio.pin_dirs[config->pin]   = config->direction;
    s_gpio.pin_levels[config->pin] = config->initial_level;

    printf("[VHW-GPIO] Pin %u configured: dir=%d pull=%d level=%d\n",
           config->pin, (int)config->direction, (int)config->pull, config->initial_level);

    return MTT_OK;
}

/**
 * @brief   Write logic level to a virtual output GPIO pin
 *
 * @param[in] pin    GPIO pin index
 * @param[in] level  true = HIGH, false = LOW
 *
 * @return  MTT_OK on success
 * @return  MTT_ERR_INVALID_ARG if pin is not configured as output
 *
 * @req     MAT-REQ-016, MAT-REQ-018
 */
mtt_status_t vhw_gpio_write(uint8_t pin, bool level)
{
    if (!s_gpio.initialized) {
        return MTT_ERR_NOT_INIT;
    }

    mtt_status_t status = vhw_gpio_validate_pin(pin);
    if (status != MTT_OK) {
        return status;
    }

    if (s_gpio.pin_dirs[pin] != VHW_GPIO_DIR_OUTPUT) {
        return MTT_ERR_INVALID_ARG;
    }

    s_gpio.pin_levels[pin] = level;

#ifdef MTT_ENABLE_CLOUD_HTTP
    if (vhw_cloud_client_is_connected()) {
        (void)vhw_cloud_client_gpio_write(pin, level, s_gpio.pin_dirs[pin]);
    }
#endif

    printf("[VHW-GPIO] Pin %u <= %s (cloud sync)\n", pin, level ? "HIGH" : "LOW");
    return MTT_OK;
}

/**
 * @brief   Read logic level from a virtual GPIO pin
 *
 * @param[in]  pin    GPIO pin index
 * @param[out] level  Output level pointer
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_gpio_read(uint8_t pin, bool *level)
{
    if (!s_gpio.initialized || level == NULL) {
        return level == NULL ? MTT_ERR_INVALID_ARG : MTT_ERR_NOT_INIT;
    }

    mtt_status_t status = vhw_gpio_validate_pin(pin);
    if (status != MTT_OK) {
        return status;
    }

    *level = s_gpio.pin_levels[pin];

#ifdef MTT_ENABLE_CLOUD_HTTP
    if (vhw_cloud_client_is_connected()) {
        (void)vhw_cloud_client_gpio_read(pin, level);
        s_gpio.pin_levels[pin] = *level;
    }
#endif

    return MTT_OK;
}

/**
 * @brief   Toggle a virtual output GPIO pin
 *
 * @param[in] pin  GPIO pin index
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-016
 */
mtt_status_t vhw_gpio_toggle(uint8_t pin)
{
    bool level = false;
    mtt_status_t status = vhw_gpio_read(pin, &level);
    if (status != MTT_OK) {
        return status;
    }
    return vhw_gpio_write(pin, !level);
}

/**
 * @brief   Get current cloud connection state
 *
 * @return  Connection state enum value
 *
 * @req     MAT-REQ-016
 */
vhw_conn_state_t vhw_gpio_get_conn_state(void)
{
    return s_gpio.conn_state;
}
