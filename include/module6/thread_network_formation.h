/**
 * @file    thread_network_formation.h
 * @brief   Thread network creation and device joining API
 * @req     MAT-REQ-020, MAT-REQ-023
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_NETWORK_FORMATION_H
#define THREAD_NETWORK_FORMATION_H

#include "module6/thread_formation_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    thread_network_config_t network;
    bool                    created;
    bool                    running;
    size_t                  joined_devices;
} thread_network_formation_t;

mtt_status_t thread_network_formation_create(thread_network_formation_t *form);
mtt_status_t thread_network_formation_start(thread_network_formation_t *form);
mtt_status_t thread_network_formation_join_device(thread_network_formation_t *form,
                                                  const thread_matter_device_join_t *device);
void thread_network_formation_print_status(const thread_network_formation_t *form);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_NETWORK_FORMATION_H */
