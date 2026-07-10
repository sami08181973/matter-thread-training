#!/usr/bin/env python3
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# Unauthorized copying, distribution, or modification is strictly prohibited.
# =============================================================================

"""
Matter Commissioning Simulator for Cloud Virtual Hardware Lab
=============================================================
Simulates CHIP Tool (TOOL-006) commissioning against virtual devices.

Requirements: MAT-REQ-008, MAT-REQ-009, MAT-REQ-034
Tools:        TOOL-006, TOOL-007, TOOL-008
"""

from __future__ import annotations

import argparse
import json
import sys
from dataclasses import dataclass
from enum import Enum


class CommissionMethod(Enum):
    """Matter commissioning entry method."""

    QR_CODE = "qr"
    MANUAL_CODE = "manual"


@dataclass
class CommissionPayload:
    """QR and Manual Pairing Code payload (mirrors C struct)."""

    vendor_id: int
    product_id: int
    discriminator: int
    setup_pin: str
    qr_payload: str
    manual_code: str


def generate_payload(vendor_id: int, product_id: int) -> CommissionPayload:
    """
    Generate Matter commissioning payloads for cloud lab exercises.

    Args:
        vendor_id:  Vendor identifier (e.g. 0xFFF1).
        product_id: Product identifier (e.g. 0x8001).

    Returns:
        CommissionPayload with QR and manual pairing strings.

    Requirement: MAT-REQ-009
    """
    pin = "20202021"
    disc = 3840
    qr = f"MT:Y.K90SJ.5489G00{pin}{disc:04X}{product_id:04X}{vendor_id:08X}"
    manual = f"{disc:04d}{pin}"
    return CommissionPayload(vendor_id, product_id, disc, pin, qr, manual)


def simulate_pase(setup_pin: str) -> bool:
    """
    Simulate PASE session establishment with virtual controller.

    Args:
        setup_pin: Setup PIN from pairing code.

    Returns:
        True if PASE handshake succeeds.

    Requirement: MAT-REQ-010
    """
    if not setup_pin or len(setup_pin) < 4:
        print("[ERROR] Invalid setup PIN", file=sys.stderr)
        return False
    print(f"[PASE] Session established with PIN hash (training stub)")
    return True


def run_commission(method: CommissionMethod, payload: CommissionPayload) -> int:
    """
    Execute commissioning flow against cloud virtual device.

    Args:
        method:  QR or Manual commissioning method.
        payload: Pairing payload structure.

    Returns:
        Exit code 0 on success, 1 on failure.

    Requirements: MAT-REQ-008, MAT-REQ-034
    """
    print(f"=== Matter Commissioning Simulator [{method.value}] ===")
    print(f"QR Payload   : {payload.qr_payload}")
    print(f"Manual Code  : {payload.manual_code}")

    if not simulate_pase(payload.setup_pin):
        print("[TROUBLESHOOT] See MAT-REQ-034 checklist in matter_diagnostics.c")
        return 1

    print("[OK] Commissioning complete — operational CASE session ready")
    return 0


def main() -> int:
    """CLI entry point."""
    parser = argparse.ArgumentParser(description="Matter commissioning cloud simulator")
    parser.add_argument("--method", choices=["qr", "manual"], default="qr")
    parser.add_argument("--vendor-id", type=lambda x: int(x, 0), default=0xFFF1)
    parser.add_argument("--product-id", type=lambda x: int(x, 0), default=0x8001)
    parser.add_argument("--json", action="store_true", help="Output payload as JSON")
    args = parser.parse_args()

    payload = generate_payload(args.vendor_id, args.product_id)

    if args.json:
        print(json.dumps(payload.__dict__, indent=2))
        return 0

    return run_commission(CommissionMethod(args.method), payload)


if __name__ == "__main__":
    sys.exit(main())
