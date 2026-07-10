/**
 * @file    wireshark_demo.h
 * @brief   Wireshark capture demo descriptors for Module 1 lab
 * @details Provides display-filter cheat sheet and sample frame metadata that
 *          mirrors tools/wireshark_helpers.py and the HTML GUI demo panel.
 *
 * @req     MAT-REQ-033, MAT-REQ-001
 * @tool    TOOL-013 (Wireshark), TOOL-015
 * @module  Module 1
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef WIRESHARK_DEMO_H
#define WIRESHARK_DEMO_H

#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define WIRESHARK_DEMO_MAX_FILTERS 12U

/**
 * @struct wireshark_filter_entry_t
 * @brief  Wireshark display filter with lab context
 */
typedef struct {
    const char *name;
    const char *filter_expr;
    const char *purpose;
    const char *req_id;
} wireshark_filter_entry_t;

/**
 * @struct wireshark_demo_frame_t
 * @brief  Synthetic frame metadata for GUI / console walkthrough
 */
typedef struct {
    uint32_t    frame_no;
    const char *protocol_stack;  /**< e.g. "Ethernet > IPv6 > UDP > Matter" */
    const char *info_summary;
    const char *filter_hint;
} wireshark_demo_frame_t;

/**
 * @brief   Get Module 1 Wireshark filter table
 *
 * @param[out] count  Entry count
 *
 * @return  Static filter array
 *
 * @caller  module1_lab_main.c, wireshark_demo.c
 */
const wireshark_filter_entry_t *wireshark_demo_get_filters(size_t *count);

/**
 * @brief   Get sample frames for Matter commissioning demo
 *
 * @param[out] count  Frame count
 *
 * @return  Static frame array
 */
const wireshark_demo_frame_t *wireshark_demo_get_sample_frames(size_t *count);

/**
 * @brief   Print Wireshark filter guide to stdout (console demo)
 *
 * @caller  module1_lab_main.c :: main()
 * @callee  tools/wireshark_helpers.py (companion Python tool)
 */
void wireshark_demo_print_filter_guide(void);

/**
 * @brief   Print sample frame walkthrough for training capture analysis
 *
 * @caller  module1_lab_main.c :: main()
 */
void wireshark_demo_print_frame_walkthrough(void);

/**
 * @brief   Export filter table as JSON for HTML GUI (writes to path)
 *
 * @param[in] output_path  Destination file (e.g. build/module1_filters.json)
 *
 * @return  MTT_OK on success
 *
 * @caller  module1_lab_main.c when --export-gui is passed
 */
mtt_status_t wireshark_demo_export_json(const char *output_path);

#ifdef __cplusplus
}
#endif

#endif /* WIRESHARK_DEMO_H */
