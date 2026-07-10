/**
 * @file    thread_communication_lab.h
 * @brief   Unicast and multicast communication lab
 * @req     MAT-REQ-025
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_COMMUNICATION_LAB_H
#define THREAD_COMMUNICATION_LAB_H

#include "module6/thread_network_formation.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t thread_communication_lab_run(const thread_network_formation_t *form);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_COMMUNICATION_LAB_H */
