/**
 * @file    matter_diagnostics.h
 * @brief   Matter diagnostics, logging, and troubleshooting support
 * @req     MAT-REQ-032, MAT-REQ-034
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_DIAGNOSTICS_H
#define MATTER_DIAGNOSTICS_H

#include <stdint.h>
#include <stddef.h>
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MTT_LOG_ERROR = 0,
    MTT_LOG_WARN,
    MTT_LOG_INFO,
    MTT_LOG_DEBUG,
    MTT_LOG_TRACE
} mtt_log_level_t;

typedef struct {
    uint32_t commission_failures;
    uint32_t session_errors;
    uint32_t thread_tx_packets;
    uint32_t thread_rx_packets;
    uint32_t matter_interactions;
    uint32_t uptime_sec;
} matter_diag_stats_t;

mtt_status_t matter_diag_init(mtt_log_level_t level, const char *log_file);
mtt_status_t matter_diag_log(mtt_log_level_t level, const char *req_tag,
                             const char *func, const char *fmt, ...);
mtt_status_t matter_diag_get_stats(matter_diag_stats_t *stats);
mtt_status_t matter_diag_dump_network_state(void);
mtt_status_t matter_diag_troubleshoot_commission(void);

#define MTT_LOG(level, req, fmt, ...) \
    matter_diag_log((level), (req), __func__, (fmt), ##__VA_ARGS__)

#ifdef __cplusplus
}
#endif

#endif /* MATTER_DIAGNOSTICS_H */
