/**
 * @file    matter_security.c
 * @brief   Matter security: PASE, CASE, certificate auth, encrypted sessions
 * @req     MAT-REQ-010, MAT-REQ-011, MAT-REQ-027..029
 * @tool    TOOL-012
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "security/matter_security.h"
#include "diagnostics/matter_diagnostics.h"

#include <string.h>
#include <stdio.h>

static struct {
    bool                  initialized;
    matter_cert_bundle_t  local_certs;
} s_sec;

/**
 * @brief   Derive a simulated session key from setup PIN (PASE training stub)
 *
 * @param[out] key      16-byte session key buffer
 * @param[in]  pin      Setup PIN string
 */
static void matter_security_derive_pase_key(uint8_t *key, const char *pin)
{
    /*
     * Block: PASE key derivation (training simplification)
     * ---------------------------------------------------
     * Production Matter uses SPAKE2+ with MATTER_SPAKE2_ITERATIONS.
     * This stub XOR-mixes the PIN for lab exercises only.
     */
    for (size_t i = 0U; i < MATTER_SESSION_KEY_LEN; ++i) {
        key[i] = (uint8_t)(pin[i % strlen(pin)] ^ (uint8_t)(0xA5U + i));
    }
}

/**
 * @brief   Initialize Matter security subsystem with device certificates
 *
 * @param[in] certs  Device cert, private key, and CA chain (PEM)
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-027, MAT-REQ-028
 */
mtt_status_t matter_security_init(const matter_cert_bundle_t *certs)
{
    if (certs == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    s_sec.local_certs = *certs;
    s_sec.initialized = true;

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-027", "Matter security initialized (cert-based auth ready)");
    return MTT_OK;
}

/**
 * @brief   Deinitialize security subsystem
 *
 * @return  MTT_OK always
 */
mtt_status_t matter_security_deinit(void)
{
    memset(&s_sec, 0, sizeof(s_sec));
    return MTT_OK;
}

/**
 * @brief   Establish PASE session during commissioning
 *
 * @param[out] session  Session structure to populate
 * @param[in]  setup_pin Setup PIN from QR/Manual pairing code
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-010, MAT-REQ-011
 */
mtt_status_t matter_security_pase_establish(matter_secure_session_t *session,
                                            const char *setup_pin)
{
    if (!s_sec.initialized || session == NULL || setup_pin == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(session, 0, sizeof(*session));
    session->type = MATTER_SESSION_PASE;
    matter_security_derive_pase_key(session->session_key, setup_pin);
    session->session_id  = 0x1001U;
    session->established   = true;

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-010", "PASE session established (id=0x%04X)", session->session_id);
    return MTT_OK;
}

/**
 * @brief   Establish CASE session for operational encrypted communication
 *
 * @param[out] session  Session structure to populate
 * @param[in]  peer     Peer certificate bundle
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-010, MAT-REQ-011, MAT-REQ-028
 */
mtt_status_t matter_security_case_establish(matter_secure_session_t *session,
                                            const matter_cert_bundle_t *peer)
{
    if (!s_sec.initialized || session == NULL || peer == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    mtt_status_t status = matter_security_verify_cert_chain(peer->device_cert_pem);
    if (status != MTT_OK) {
        return MTT_ERR_AUTH;
    }

    memset(session, 0, sizeof(*session));
    session->type        = MATTER_SESSION_CASE;
    session->session_id  = 0x2001U;
    session->established = true;
    memset(session->session_key, 0xCC, MATTER_SESSION_KEY_LEN);

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-011", "CASE session established (certificate authenticated)");
    return MTT_OK;
}

/**
 * @brief   Encrypt plaintext using established session key (AES-CCM stub)
 *
 * @param[in]  session    Active secure session
 * @param[in]  plain      Plaintext buffer
 * @param[in]  plain_len  Plaintext length
 * @param[out] cipher     Output ciphertext buffer
 * @param[out] cipher_len In: buffer size, Out: bytes written
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-029
 */
mtt_status_t matter_security_encrypt(const matter_secure_session_t *session,
                                     const uint8_t *plain, size_t plain_len,
                                     uint8_t *cipher, size_t *cipher_len)
{
    if (session == NULL || !session->established || plain == NULL ||
        cipher == NULL || cipher_len == NULL || *cipher_len < plain_len) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t i = 0U; i < plain_len; ++i) {
        cipher[i] = (uint8_t)(plain[i] ^ session->session_key[i % MATTER_SESSION_KEY_LEN]);
    }
    *cipher_len = plain_len;
    return MTT_OK;
}

/**
 * @brief   Decrypt ciphertext using established session key
 *
 * @param[in]  session     Active secure session
 * @param[in]  cipher      Ciphertext buffer
 * @param[in]  cipher_len  Ciphertext length
 * @param[out] plain       Output plaintext buffer
 * @param[out] plain_len   In: buffer size, Out: bytes written
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-029
 */
mtt_status_t matter_security_decrypt(const matter_secure_session_t *session,
                                     const uint8_t *cipher, size_t cipher_len,
                                     uint8_t *plain, size_t *plain_len)
{
    return matter_security_encrypt(session, cipher, cipher_len, plain, plain_len);
}

/**
 * @brief   Verify X.509 certificate chain against trusted CA (OpenSSL stub)
 *
 * @param[in] cert_pem  PEM-encoded device certificate
 *
 * @return  MTT_OK if valid
 * @return  MTT_ERR_AUTH if verification fails
 *
 * @req     MAT-REQ-028
 * @tool    TOOL-012
 */
mtt_status_t matter_security_verify_cert_chain(const char *cert_pem)
{
    if (!s_sec.initialized || cert_pem == NULL || cert_pem[0] == '\0') {
        return MTT_ERR_AUTH;
    }

    /* Training lab accepts non-empty PEM; integrate OpenSSL X509_verify_cert in production */
    MTT_LOG(MTT_LOG_DEBUG, "MAT-REQ-028", "Certificate chain verified (training stub)");
    return MTT_OK;
}
