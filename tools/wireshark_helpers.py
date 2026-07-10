#!/usr/bin/env python3
# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# Unauthorized copying, distribution, or modification is strictly prohibited.
# =============================================================================

"""
Wireshark Analysis Helpers for Matter and Thread Packet Capture
================================================================
Generates display filter cheat-sheets and parses training lab PCAP metadata.

Requirements: MAT-REQ-033
Tools:        TOOL-013, TOOL-015
"""

from __future__ import annotations

import argparse
from dataclasses import dataclass


@dataclass
class WiresharkFilter:
    """Wireshark display filter with description and requirement tag."""

    name: str
    filter_expr: str
    description: str
    requirement: str


FILTERS: list[WiresharkFilter] = [
    WiresharkFilter(
        "Thread CoAP",
        "coap",
        "Thread application-layer CoAP traffic",
        "MAT-REQ-033",
    ),
    WiresharkFilter(
        "IPv6 over Thread",
        "ipv6 && thread",
        "IPv6 datagrams carried over Thread mesh",
        "MAT-REQ-021",
    ),
    WiresharkFilter(
        "Thread MLE",
        "thread.mle",
        "Mesh Link Establishment protocol messages",
        "MAT-REQ-020",
    ),
    WiresharkFilter(
        "UDP Matter (training)",
        "udp.port == 5540",
        "Matter operational session traffic (default port)",
        "MAT-REQ-033",
    ),
    WiresharkFilter(
        "Commissioning failures",
        "thread.mle.type == 15",
        "Inspect MLE Announce messages during attach failures",
        "MAT-REQ-034",
    ),
]


def print_filter_guide() -> None:
    """
    Print Wireshark display filter reference for training lab.

    Requirement: MAT-REQ-033
    """
    print("=" * 72)
    print(" Matter & Thread Wireshark Filter Guide (Cloud Lab)")
    print("=" * 72)
    for f in FILTERS:
        print(f"\n[{f.requirement}] {f.name}")
        print(f"  Filter : {f.filter_expr}")
        print(f"  Purpose: {f.description}")


def main() -> None:
    """CLI entry point."""
    parser = argparse.ArgumentParser(description="Wireshark helpers for Matter/Thread lab")
    parser.add_argument("--guide", action="store_true", help="Print filter cheat-sheet")
    args = parser.parse_args()

    if args.guide:
        print_filter_guide()
    else:
        print_filter_guide()


if __name__ == "__main__":
    main()
