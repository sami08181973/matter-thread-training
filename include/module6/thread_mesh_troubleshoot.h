/**
 * @file    thread_mesh_troubleshoot.h
 * @brief   Thread mesh network troubleshooting lab
 * @req     MAT-REQ-026, MAT-REQ-034
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_MESH_TROUBLESHOOT_H
#define THREAD_MESH_TROUBLESHOOT_H

#include "module6/thread_network_formation.h"

#ifdef __cplusplus
extern "C" {
#endif

void thread_mesh_troubleshoot_print_checklist(void);
mtt_status_t thread_mesh_troubleshoot_analyze(const thread_network_formation_t *form);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_MESH_TROUBLESHOOT_H */
