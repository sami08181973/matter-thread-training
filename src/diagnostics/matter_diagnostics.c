/**
 * @file    matter_diagnostics.c
 * @brief   Diagnostics, structured logging, and troubleshooting helpers
 * @req     MAT-REQ-032, MAT-REQ-034
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

static struct {
    bool               initialized;
    mtt_log_level_t    level;
    FILE              *log_file;
    matter_diag_stats_t stats;
    time_t             start_time;
} s_diag;

static const char *s_level_str[] = { "ERROR", "WARN", "INFO", "DEBUG", "TRACE" };

/**
 * @brief   Initialize diagnostics and logging subsystem
 *
 * @param[in] level     Minimum log level to emit
 * @param[in] log_file  Optional log file path (NULL = stdout only)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-032
 */
mtt_status_t matter_diag_init(mtt_log_level_t level, const char *log_file)
{
    memset(&s_diag, 0, sizeof(s_diag));
    s_diag.level      = level;
    s_diag.start_time = time(NULL);

    if (log_file != NULL) {
        s_diag.log_file = fopen(log_file, "a");
    }

    s_diag.initialized = true;
    return MTT_OK;
}

/**
 * @brief   Emit structured log message with requirement traceability tag
 *
 * @param[in] level   Log severity
 * @param[in] req_tag Requirement ID tag (e.g. "MAT-REQ-032")
 * @param[in] func    Calling function name
 * @param[in] fmt     printf-style format string
 * @param[in] ...     Format arguments
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-032
 */
mtt_status_t matter_diag_log(mtt_log_level_t level, const char *req_tag,
                             const char *func, const char *fmt, ...)
{
    if (!s_diag.initialized || level > s_diag.level) {
        return MTT_OK;
    }

    va_list args;
    va_start(args, fmt);

    FILE *out = s_diag.log_file != NULL ? s_diag.log_file : stdout;
    fprintf(out, "[%s][%s][%s] ", s_level_str[level], req_tag, func);
    vfprintf(out, fmt, args);
    fprintf(out, "\n");
    fflush(out);

    va_end(args);
    ++s_diag.stats.matter_interactions;
    return MTT_OK;
}

/**
 * @brief   Retrieve aggregated diagnostic statistics
 *
 * @param[out] stats  Statistics structure
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-032
 */
mtt_status_t matter_diag_get_stats(matter_diag_stats_t *stats)
{
    if (!s_diag.initialized || stats == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    s_diag.stats.uptime_sec = (uint32_t)(time(NULL) - s_diag.start_time);
    *stats = s_diag.stats;
    return MTT_OK;
}

/**
 * @brief   Dump Thread and Matter network state for troubleshooting
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-032, MAT-REQ-034
 */
mtt_status_t matter_diag_dump_network_state(void)
{
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-032", "=== Network Diagnostics Dump ===");
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-032", "Thread TX packets: %u", s_diag.stats.thread_tx_packets);
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-032", "Thread RX packets: %u", s_diag.stats.thread_rx_packets);
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-032", "Commission failures: %u", s_diag.stats.commission_failures);
    return MTT_OK;
}

/**
 * @brief   Run commissioning failure troubleshooting checklist
 *
 * @return  MTT_OK after diagnostic steps complete
 *
 * @req     MAT-REQ-034
 */
mtt_status_t matter_diag_troubleshoot_commission(void)
{
    MTT_LOG(MTT_LOG_WARN, "MAT-REQ-034", "Commissioning troubleshoot checklist:");
    MTT_LOG(MTT_LOG_WARN, "MAT-REQ-034", "  1. Verify QR/Manual pairing code matches device");
    MTT_LOG(MTT_LOG_WARN, "MAT-REQ-034", "  2. Confirm PASE session establishment (MAT-REQ-010)");
    MTT_LOG(MTT_LOG_WARN, "MAT-REQ-034", "  3. Check Thread network attach status (MAT-REQ-025)");
    MTT_LOG(MTT_LOG_WARN, "MAT-REQ-034", "  4. Capture packets with Wireshark (MAT-REQ-033)");
    ++s_diag.stats.commission_failures;
    return MTT_OK;
}
