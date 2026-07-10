/**
 * @file    thread_openthread_cli.h
 * @brief   OpenThread CLI command simulation for cloud lab
 * @req     MAT-REQ-026
 * @tool    TOOL-015
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_OPENTHREAD_CLI_H
#define THREAD_OPENTHREAD_CLI_H

#include "module6/thread_network_formation.h"

#ifdef __cplusplus
extern "C" {
#endif

void thread_openthread_cli_print_commands(void);
mtt_status_t thread_openthread_cli_simulate_session(const thread_network_formation_t *form);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_OPENTHREAD_CLI_H */
