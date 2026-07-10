/**
 * @file    matter_security.h
 * @brief   Matter security: CASE, PASE, certificates, encrypted sessions
 * @req     MAT-REQ-010, MAT-REQ-011, MAT-REQ-027, MAT-REQ-028, MAT-REQ-029
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_SECURITY_H
#define MATTER_SECURITY_H

#include <stdint.h>
#include <stddef.h>
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_CERT_PEM_MAX     2048U
#define MATTER_SESSION_KEY_LEN  16U
#define MATTER_SPAKE2_ITERATIONS 1000U

typedef enum {
    MATTER_SESSION_PASE = 0,   /**< Password-authenticated during commissioning */
    MATTER_SESSION_CASE          /**< Certificate-authenticated operational */
} matter_session_type_t;

typedef struct {
    matter_session_type_t type;
    uint8_t               session_key[MATTER_SESSION_KEY_LEN];
    uint32_t              session_id;
    bool                  established;
} matter_secure_session_t;

typedef struct {
    const char *device_cert_pem;
    const char *device_key_pem;
    const char *ca_cert_pem;
} matter_cert_bundle_t;

mtt_status_t matter_security_init(const matter_cert_bundle_t *certs);
mtt_status_t matter_security_deinit(void);
mtt_status_t matter_security_pase_establish(matter_secure_session_t *session,
                                            const char *setup_pin);
mtt_status_t matter_security_case_establish(matter_secure_session_t *session,
                                            const matter_cert_bundle_t *peer);
mtt_status_t matter_security_encrypt(const matter_secure_session_t *session,
                                     const uint8_t *plain, size_t plain_len,
                                     uint8_t *cipher, size_t *cipher_len);
mtt_status_t matter_security_decrypt(const matter_secure_session_t *session,
                                     const uint8_t *cipher, size_t cipher_len,
                                     uint8_t *plain, size_t *plain_len);
mtt_status_t matter_security_verify_cert_chain(const char *cert_pem);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SECURITY_H */
