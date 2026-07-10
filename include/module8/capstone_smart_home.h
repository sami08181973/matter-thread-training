/**
 * @file    capstone_smart_home.h
 * @brief   Integrated Matter-over-Thread smart home system
 * @req     MAT-REQ-035, MAT-REQ-037
 * @module  Module 8
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef CAPSTONE_SMART_HOME_H
#define CAPSTONE_SMART_HOME_H

#include "module2/smart_lighting_system.h"
#include "module3/smart_plug_system.h"
#include "module6/thread_network_formation.h"
#include "module8/capstone_env_sensor.h"
#include "module8/capstone_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    smart_lighting_system_t    light;
    smart_plug_system_t        plug;
    capstone_env_sensor_t      sensor;
    thread_network_formation_t thread;
    bool                       mesh_ready;
    bool                       otbr_ready;
    size_t                     commissioned_count;
} capstone_smart_home_t;

mtt_status_t capstone_smart_home_init(capstone_smart_home_t *home);
mtt_status_t capstone_smart_home_start_thread(capstone_smart_home_t *home);
void capstone_smart_home_print_architecture(const capstone_smart_home_t *home);

#ifdef __cplusplus
}
#endif

#endif /* CAPSTONE_SMART_HOME_H */
