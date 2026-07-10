/**
 * @file    matter_secure_communication_lab.c
 * @brief   Encrypted communication lab
 * @req     MAT-REQ-029
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_secure_communication_lab.h"

#include <stdio.h>
#include <string.h>

mtt_status_t matter_secure_communication_lab_run(const matter_secure_session_t *session)
{
    const char *plain_msg = "Matter Invoke On/Off cluster";
    uint8_t cipher[128];
    uint8_t decrypted[128];
    size_t cipher_len = sizeof(cipher);
    size_t plain_len  = sizeof(decrypted);
    mtt_status_t st;

    if (session == NULL || !session->established) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Secure Communication Lab (AES-CCM stub) ===\n");

    st = matter_security_encrypt(session, (const uint8_t *)plain_msg, strlen(plain_msg),
                                 cipher, &cipher_len);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Encrypted %zu bytes — session type=%s\n",
           strlen(plain_msg),
           session->type == MATTER_SESSION_CASE ? "CASE" : "PASE");

    st = matter_security_decrypt(session, cipher, cipher_len, decrypted, &plain_len);
    if (st != MTT_OK) {
        return st;
    }
    decrypted[plain_len < sizeof(decrypted) ? plain_len : sizeof(decrypted) - 1U] = '\0';

    if (strcmp((const char *)decrypted, plain_msg) != 0) {
        return MTT_ERR_AUTH;
    }

    printf("[OK] Decrypted message verified: \"%s\"\n", (const char *)decrypted);
    return MTT_OK;
}
