/**
 * @file    matter_security_walkthrough.h
 * @brief   Matter security model walkthrough API
 * @req     MAT-REQ-027, MAT-REQ-028, MAT-REQ-029
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_SECURITY_WALKTHROUGH_H
#define MATTER_SECURITY_WALKTHROUGH_H

#ifdef __cplusplus
extern "C" {
#endif

void matter_security_print_model(void);
void matter_security_print_certificates(void);
void matter_security_print_authentication(void);
void matter_security_print_encryption(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SECURITY_WALKTHROUGH_H */
