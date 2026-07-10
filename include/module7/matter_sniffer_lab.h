/**
 * @file    matter_sniffer_lab.h
 * @brief   Wireshark & OpenThread sniffer packet analysis lab
 * @req     MAT-REQ-033, MAT-REQ-032
 * @tool    TOOL-013, TOOL-015
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef MATTER_SNIFFER_LAB_H
#define MATTER_SNIFFER_LAB_H

#ifdef __cplusplus
extern "C" {
#endif

void matter_sniffer_print_wireshark_filters(void);
void matter_sniffer_print_openthread_sniffer(void);
void matter_sniffer_print_cloud_capture_guide(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_SNIFFER_LAB_H */
