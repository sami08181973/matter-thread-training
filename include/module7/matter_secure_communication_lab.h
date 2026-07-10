/**
 * @file    matter_secure_communication_lab.h
 * @brief   Secure encrypted communication lab
 * @req     MAT-REQ-029
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_SECURE_COMMUNICATION_LAB_H
#define MATTER_SECURE_COMMUNICATION_LAB_H

#include "security/matter_security.h"

#ifdef __cplusplus
extern "C" {
#endif

mtt_status_t matter_secure_communication_lab_run(const matter_secure_session_t *session);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SECURE_COMMUNICATION_LAB_H */
