/**
 * @file    wireshark_demo.c
 * @brief   Wireshark demo filters and sample frame walkthrough
 * @req     MAT-REQ-033, MAT-REQ-001
 * @tool    TOOL-013
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module1/wireshark_demo.h"

#include <stdio.h>
#include <string.h>

static const wireshark_filter_entry_t s_filters[] = {
    { "Matter operational UDP", "udp.port == 5540",
      "Default Matter operational session port", "MAT-REQ-033" },
    { "BLE commissioning", "btle",
      "BLE advertisements during Matter commissioning", "MAT-REQ-008" },
    { "Thread MLE", "thread.mle",
      "Mesh Link Establishment attach/join", "MAT-REQ-020" },
    { "IPv6 over Thread", "ipv6 && thread",
      "IPv6 datagrams on Thread mesh", "MAT-REQ-021" },
    { "CoAP (Thread app)", "coap",
      "CoAP application traffic on Thread", "MAT-REQ-033" },
    { "mDNS discovery", "mdns",
      "Matter commissioner discovery (_matter._tcp)", "MAT-REQ-001" },
    { "Wi-Fi data path", "wlan",
      "Wi-Fi transport for Matter-over-Wi-Fi devices", "MAT-REQ-002" },
    { "CASE handshake", "udp.port == 5540 && frame contains \"CASE\"",
      "Operational CASE session (training filter)", "MAT-REQ-010" },
};

static const wireshark_demo_frame_t s_frames[] = {
    { 1, "BLE > L2CAP > ATT", "Commissioning advertisement (UUID 0xFFF6)",
      "btle" },
    { 12, "Wi-Fi > IPv6 > UDP", "PASE session establishment",
      "udp.port == 5540" },
    { 45, "Thread > IPv6 > UDP", "CASE Sigma1 message",
      "ipv6 && thread && udp.port == 5540" },
    { 78, "Thread > IPv6 > UDP > Matter", "Invoke On/Off cluster command",
      "udp.port == 5540" },
    { 102, "IPv6 > CoAP", "Thread network diagnostic (MLE neighbor)",
      "thread.mle" },
};

/**
 * @brief   Get Module 1 Wireshark filter table
 */
const wireshark_filter_entry_t *wireshark_demo_get_filters(size_t *count)
{
    if (count != NULL) {
        *count = sizeof(s_filters) / sizeof(s_filters[0]);
    }
    return s_filters;
}

/**
 * @brief   Get sample frames for demo walkthrough
 */
const wireshark_demo_frame_t *wireshark_demo_get_sample_frames(size_t *count)
{
    if (count != NULL) {
        *count = sizeof(s_frames) / sizeof(s_frames[0]);
    }
    return s_frames;
}

/**
 * @brief   Print Wireshark filter guide
 */
void wireshark_demo_print_filter_guide(void)
{
    size_t n = 0U;
    const wireshark_filter_entry_t *filters = wireshark_demo_get_filters(&n);

    printf("\n=== Wireshark Demo — Display Filters (Module 1) ===\n");
    for (size_t i = 0U; i < n; ++i) {
        printf("\n[%s] %s\n", filters[i].req_id, filters[i].name);
        printf("  Filter : %s\n", filters[i].filter_expr);
        printf("  Purpose: %s\n", filters[i].purpose);
    }
}

/**
 * @brief   Print sample frame walkthrough
 */
void wireshark_demo_print_frame_walkthrough(void)
{
    size_t n = 0U;
    const wireshark_demo_frame_t *frames = wireshark_demo_get_sample_frames(&n);

    printf("\n=== Wireshark Demo — Sample Frame Walkthrough ===\n");
    printf("%-6s %-28s %-40s Filter\n", "Frame", "Stack", "Info");

    for (size_t i = 0U; i < n; ++i) {
        printf("%-6u %-28s %-40s %s\n",
               frames[i].frame_no,
               frames[i].protocol_stack,
               frames[i].info_summary,
               frames[i].filter_hint);
    }
}

/**
 * @brief   Export filter table as JSON for HTML GUI
 */
mtt_status_t wireshark_demo_export_json(const char *output_path)
{
    if (output_path == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    FILE *fp = fopen(output_path, "w");
    if (fp == NULL) {
        return MTT_ERR_IO;
    }

    size_t fn = 0U;
    size_t frn = 0U;
    const wireshark_filter_entry_t *filters = wireshark_demo_get_filters(&fn);
    const wireshark_demo_frame_t *frames = wireshark_demo_get_sample_frames(&frn);

    fprintf(fp, "{\n  \"filters\": [\n");
    for (size_t i = 0U; i < fn; ++i) {
        fprintf(fp,
                "    {\"name\":\"%s\",\"filter\":\"%s\",\"purpose\":\"%s\",\"req\":\"%s\"}%s\n",
                filters[i].name,
                filters[i].filter_expr,
                filters[i].purpose,
                filters[i].req_id,
                (i + 1U < fn) ? "," : "");
    }
    fprintf(fp, "  ],\n  \"frames\": [\n");
    for (size_t i = 0U; i < frn; ++i) {
        fprintf(fp,
                "    {\"no\":%u,\"stack\":\"%s\",\"info\":\"%s\",\"filter\":\"%s\"}%s\n",
                frames[i].frame_no,
                frames[i].protocol_stack,
                frames[i].info_summary,
                frames[i].filter_hint,
                (i + 1U < frn) ? "," : "");
    }
    fprintf(fp, "  ]\n}\n");

    fclose(fp);
    return MTT_OK;
}
