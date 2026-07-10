/**
 * @file    matter_thread_network.h
 * @brief   Connect Matter-enabled IoT devices on Thread network
 * @req     MAT-REQ-025, MAT-REQ-035, MAT-REQ-036
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_THREAD_NETWORK_H
#define MATTER_THREAD_NETWORK_H

#include "module6/thread_network_formation.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_thread_network_create_iot_mesh(thread_network_formation_t *form);
mtt_status_t matter_thread_network_connect_devices(thread_network_formation_t *form);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_THREAD_NETWORK_H */
