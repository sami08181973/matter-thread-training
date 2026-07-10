/**
 * @file    mtt_common.h
 * @brief   Common types, error codes, and macros for Matter/Thread training
 * @details Shared definitions used across virtual hardware, Matter, Thread,
 *          security, OTA, and diagnostics modules. Designed for cloud-based
 *          virtual hardware labs where physical boards are replaced by
 *          simulator endpoints (TOOL-019, TOOL-020).
 *
 * @req     MAT-REQ-037
 * @tool    TOOL-001, TOOL-008, TOOL-009
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MTT_COMMON_H
#define MTT_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* -------------------------------------------------------------------------- */
/* Version and build metadata                                                 */
/* -------------------------------------------------------------------------- */

#define MTT_VERSION_MAJOR   1
#define MTT_VERSION_MINOR   0
#define MTT_VERSION_PATCH   0

#define MTT_PLATFORM_VIRTUAL_HW   1
#define MTT_PLATFORM_CLOUD_LAB    1

/* -------------------------------------------------------------------------- */
/* Unified status codes                                                       */
/* -------------------------------------------------------------------------- */

typedef enum {
    MTT_OK                  =  0,
    MTT_ERR_INVALID_ARG     = -1,
    MTT_ERR_NOT_INIT        = -2,
    MTT_ERR_TIMEOUT         = -3,
    MTT_ERR_NO_MEMORY       = -4,
    MTT_ERR_IO              = -5,
    MTT_ERR_AUTH            = -6,
    MTT_ERR_COMMISSION      = -7,
    MTT_ERR_CLUSTER         = -8,
    MTT_ERR_THREAD          = -9,
    MTT_ERR_OTA             = -10,
    MTT_ERR_INTEGRITY       = -11,
} mtt_status_t;

/* -------------------------------------------------------------------------- */
/* Requirement traceability tag (embedded in logs and test reports)           */
/* -------------------------------------------------------------------------- */

#define MTT_REQ_TAG(req_id)  "[REQ:" req_id "]"

#ifdef __cplusplus
}
#endif

#endif /* MTT_COMMON_H */
