#!/usr/bin/env python3
# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

"""
Module 1 Wireshark Demo — GUI data generator and filter lab
============================================================
Companion to src/module1/wireshark_demo.c and docs/modules/module1/index.html

Requirements: MAT-REQ-001, MAT-REQ-033
Tools:        TOOL-013 (Wireshark)
"""

from __future__ import annotations

import argparse
import json
import sys
from dataclasses import asdict, dataclass


@dataclass
class WiresharkFilter:
    name: str
    filter_expr: str
    purpose: str
    requirement: str


@dataclass
class DemoFrame:
    frame_no: int
    protocol_stack: str
    info_summary: str
    filter_hint: str


MODULE1_FILTERS: list[WiresharkFilter] = [
    WiresharkFilter("Matter operational UDP", "udp.port == 5540",
                    "Matter operational session (default port)", "MAT-REQ-033"),
    WiresharkFilter("BLE commissioning", "btle",
                    "BLE advertisements during Matter commissioning", "MAT-REQ-008"),
    WiresharkFilter("Thread MLE", "thread.mle",
                    "Mesh Link Establishment attach/join", "MAT-REQ-020"),
    WiresharkFilter("IPv6 over Thread", "ipv6 && thread",
                    "IPv6 datagrams on Thread mesh", "MAT-REQ-021"),
    WiresharkFilter("mDNS Matter discovery", "mdns",
                    "Commissioner discovers _matter._tcp", "MAT-REQ-001"),
    WiresharkFilter("Wi-Fi Matter path", "wlan && udp.port == 5540",
                    "Matter-over-Wi-Fi operational traffic", "MAT-REQ-002"),
]


MODULE1_FRAMES: list[DemoFrame] = [
    DemoFrame(1, "BLE > L2CAP > ATT", "Commissioning advertisement (UUID 0xFFF6)", "btle"),
    DemoFrame(12, "Wi-Fi > IPv6 > UDP", "PASE session establishment", "udp.port == 5540"),
    DemoFrame(45, "Thread > IPv6 > UDP", "CASE Sigma1 message", "ipv6 && thread && udp.port == 5540"),
    DemoFrame(78, "Thread > IPv6 > UDP > Matter", "Invoke On/Off cluster command", "udp.port == 5540"),
]


def print_console_demo() -> None:
    """Print Wireshark demo matching C lab output."""
    print("=" * 72)
    print(" Module 1 — Wireshark Demo (Python companion)")
    print("=" * 72)
    for f in MODULE1_FILTERS:
        print(f"\n[{f.requirement}] {f.name}")
        print(f"  Filter : {f.filter_expr}")
        print(f"  Purpose: {f.purpose}")
    print("\n--- Sample frames ---")
    for fr in MODULE1_FRAMES:
        print(f"  #{fr.frame_no}: {fr.protocol_stack} — {fr.info_summary}")


def export_json(path: str) -> None:
    """Export GUI JSON consumed by docs/modules/module1/assets/module1.js."""
    payload = {
        "filters": [asdict(f) for f in MODULE1_FILTERS],
        "frames": [asdict(fr) for fr in MODULE1_FRAMES],
    }
    with open(path, "w", encoding="utf-8") as fp:
        json.dump(payload, fp, indent=2)
    print(f"[OK] Wrote {path}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Module 1 Wireshark demo tool")
    parser.add_argument("--demo", action="store_true", help="Print console demo")
    parser.add_argument("--export-json", metavar="PATH", help="Export JSON for HTML GUI")
    args = parser.parse_args()

    if args.export_json:
        export_json(args.export_json)
    else:
        print_console_demo()


if __name__ == "__main__":
    main()
