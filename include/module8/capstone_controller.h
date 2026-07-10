/**
 * @file    capstone_controller.h
 * @brief   Matter Controller — commission and control smart home devices
 * @req     MAT-REQ-008, MAT-REQ-010, MAT-REQ-011, MAT-REQ-036
 * @module  Module 8
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef CAPSTONE_CONTROLLER_H
#define CAPSTONE_CONTROLLER_H

#include "module8/capstone_smart_home.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *controller_addr;
    size_t      devices_commissioned;
} capstone_matter_controller_t;

mtt_status_t capstone_controller_init(capstone_matter_controller_t *ctrl,
                                      const char *controller_addr);
mtt_status_t capstone_controller_commission_all(capstone_matter_controller_t *ctrl,
                                                capstone_smart_home_t *home);
mtt_status_t capstone_controller_set_light(capstone_smart_home_t *home, bool on);
mtt_status_t capstone_controller_set_plug(capstone_smart_home_t *home, bool on);
mtt_status_t capstone_controller_read_sensor(capstone_smart_home_t *home,
                                             int16_t *temp_centi);

#ifdef __cplusplus
}
#endif

#endif /* CAPSTONE_CONTROLLER_H */
