/**
 * @file    thread_packet_analyzer.h
 * @brief   Thread packet analyzer — Wireshark filters for OpenThread lab
 * @req     MAT-REQ-020, MAT-REQ-026, MAT-REQ-033
 * @tool    TOOL-013, TOOL-015
 * @module  Module 5
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef THREAD_PACKET_ANALYZER_H
#define THREAD_PACKET_ANALYZER_H

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    const char *filter_expr;
    const char *purpose;
} thread_packet_filter_t;

const thread_packet_filter_t *thread_packet_analyzer_get_filters(size_t *count);
void thread_packet_analyzer_print_guide(void);
void thread_packet_analyzer_print_sample_capture(void);

#ifdef __cplusplus
}
#endif

#endif /* THREAD_PACKET_ANALYZER_H */
