/**
 * @file    thread_ipv6_addressing.h
 * @brief   Thread IPv6 addressing lab API
 * @req     MAT-REQ-021
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_IPV6_ADDRESSING_H
#define THREAD_IPV6_ADDRESSING_H

#include "module6/thread_formation_types.h"

#ifdef __cplusplus
extern "C" {
#endif

void thread_ipv6_print_addressing_guide(void);
mtt_status_t thread_ipv6_build_mesh_local(uint8_t last_byte, uint8_t out[THREAD_IPV6_ADDR_LEN]);
mtt_status_t thread_ipv6_build_multicast_all_nodes(uint8_t out[THREAD_IPV6_ADDR_LEN]);
void thread_ipv6_format(const uint8_t addr[THREAD_IPV6_ADDR_LEN], char *buf, size_t buf_len);
const char *thread_ipv6_scope_name(thread_ipv6_scope_t scope);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_IPV6_ADDRESSING_H */
