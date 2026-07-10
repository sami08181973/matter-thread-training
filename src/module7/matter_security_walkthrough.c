/**
 * @file    matter_security_walkthrough.c
 * @brief   Matter security model walkthrough
 * @req     MAT-REQ-027, MAT-REQ-028, MAT-REQ-029
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module7/matter_security_walkthrough.h"

#include <stdio.h>

void matter_security_print_model(void)
{
    printf("\n=== Matter Security Model (MAT-REQ-027) ===\n");
    printf("  Zero Trust — every message authenticated and encrypted\n");
    printf("  Commissioning Phase: PASE (setup PIN / SPAKE2+)\n");
    printf("  Operational Phase:   CASE (X.509 mutual certificates)\n");
    printf("  Access Control Lists (ACL) enforce cluster permissions\n");
    printf("  Device Attestation (DAC) validates hardware identity\n");
}

void matter_security_print_certificates(void)
{
    printf("\n=== Certificates & PKI (MAT-REQ-028) ===\n");
    printf("  PAA — Product Attestation Authority (root of trust)\n");
    printf("  PAI — Product Attestation Intermediate\n");
    printf("  DAC — Device Attestation Certificate (per device)\n");
    printf("  NOC — Node Operational Certificate (fabric membership)\n");
    printf("  Training API: matter_cert_bundle_t + verify_cert_chain()\n");
}

void matter_security_print_authentication(void)
{
    printf("\n=== Authentication (PASE / CASE) ===\n");
    printf("  PASE — Password-Authenticated Session Establishment\n");
    printf("  CASE — Certificate-Authenticated Session Establishment\n");
    printf("  Session keys derived for AES-CCM encryption\n");
}

void matter_security_print_encryption(void)
{
    printf("\n=== Encrypted Communication (MAT-REQ-029) ===\n");
    printf("  AES-CCM encrypt/decrypt on operational messages\n");
    printf("  UDP port 5540 — Matter encrypted payload\n");
    printf("  Training API: matter_security_encrypt/decrypt()\n");
}
