/**
 * @file    vhw_gpio.h
 * @brief   Virtual GPIO API for cloud-based embedded Matter training
 * @req     MAT-REQ-016
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef VHW_GPIO_H
#define VHW_GPIO_H

#include "virtual_hw/vhw_types.h"
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t vhw_gpio_init(const vhw_cloud_config_t *cloud_cfg);
mtt_status_t vhw_gpio_deinit(void);
mtt_status_t vhw_gpio_configure(const vhw_gpio_config_t *config);
mtt_status_t vhw_gpio_write(uint8_t pin, bool level);
mtt_status_t vhw_gpio_read(uint8_t pin, bool *level);
mtt_status_t vhw_gpio_toggle(uint8_t pin);
vhw_conn_state_t vhw_gpio_get_conn_state(void);

#ifdef __cplusplus
}
#endif

#endif /* VHW_GPIO_H */
