/**
 * @file    thread_ipv6_addressing.c
 * @brief   Thread IPv6 addressing lab implementation
 * @req     MAT-REQ-021
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/thread_ipv6_addressing.h"

#include <stdio.h>
#include <string.h>

void thread_ipv6_print_addressing_guide(void)
{
    printf("\n=== Thread IPv6 Addressing ===\n");
    printf("  Mesh-Local (ULA)  fd00::/64  — device unicast addresses\n");
    printf("  Link-Local        fe80::/64  — on-link neighbor communication\n");
    printf("  Realm-Local MC    ff03::/16  — scoped multicast groups\n");
    printf("  All Thread Nodes  ff02::fd   — realm-local multicast\n");
    printf("  Matter operational UDP :5540 over mesh-local unicast\n");
}

mtt_status_t thread_ipv6_build_mesh_local(uint8_t last_byte, uint8_t out[THREAD_IPV6_ADDR_LEN])
{
    if (out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(out, 0, THREAD_IPV6_ADDR_LEN);
    out[0]  = 0xFDU;
    out[15] = last_byte;
    return MTT_OK;
}

mtt_status_t thread_ipv6_build_multicast_all_nodes(uint8_t out[THREAD_IPV6_ADDR_LEN])
{
    if (out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(out, 0, THREAD_IPV6_ADDR_LEN);
    out[0]  = 0xFFU;
    out[1]  = 0x02U;
    out[15] = THREAD_MCAST_ALL_NODES_BYTE15;
    return MTT_OK;
}

void thread_ipv6_format(const uint8_t addr[THREAD_IPV6_ADDR_LEN], char *buf, size_t buf_len)
{
    if (addr == NULL || buf == NULL || buf_len == 0U) {
        return;
    }

    (void)snprintf(buf, buf_len, "fd00::%02x", addr[15]);
}

const char *thread_ipv6_scope_name(thread_ipv6_scope_t scope)
{
    switch (scope) {
    case THREAD_ADDR_MESH_LOCAL:  return "Mesh-Local (fd00::/64)";
    case THREAD_ADDR_LINK_LOCAL:  return "Link-Local (fe80::/64)";
    case THREAD_ADDR_REALM_LOCAL: return "Realm-Local Multicast";
    case THREAD_ADDR_MULTICAST:   return "Multicast (ff02::/ff03::)";
    default:                     return "Unknown scope";
    }
}
