/**
 * @file    module1_lab_main.c
 * @brief   Module 1 hands-on lab — IoT Connectivity & Matter introduction
 * @details Orchestrates ecosystem analysis, protocol comparison, Matter SDK
 *          stack overview, and Wireshark demo output. Companion HTML GUI at
 *          docs/modules/module1/index.html
 *
 * @req     MAT-REQ-001, MAT-REQ-002, MAT-REQ-003, MAT-REQ-004, MAT-REQ-033
 * @module  Module 1
 * @caller  (entry point) main()
 * @callee  iot_ecosystem.c, protocol_compare.c, matter_sdk_layers.c,
 *          wireshark_demo.c
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module1/iot_ecosystem.h"
#include "module1/protocol_compare.h"
#include "module1/matter_sdk_layers.h"
#include "module1/wireshark_demo.h"

#include <stdio.h>
#include <string.h>

/**
 * @brief   Build the training demo ecosystem with multiple vendor devices
 *
 * @details Populates a representative smart home with siloed Zigbee/Wi-Fi
 *          devices and Matter-certified endpoints for interoperability analysis.
 *
 * @param[out] eco  Ecosystem to populate
 *
 * @return  MTT_OK on success
 *
 * @caller  main()
 * @callee  iot_ecosystem_init(), iot_ecosystem_add_device()
 */
static mtt_status_t module1_build_demo_ecosystem(iot_ecosystem_t *eco)
{
    mtt_status_t st = iot_ecosystem_init(eco, "Multi-Vendor Smart Home (Training)");
    if (st != MTT_OK) {
        return st;
    }

    /* Vendor A — legacy Zigbee hub ecosystem */
    const iot_vendor_device_t dev_a_bulb = {
        .vendor_name = "VendorA",
        .device_name = "Zigbee Color Bulb",
        .device_class = IOT_DEVICE_LIGHT,
        .native_protocol = IOT_PROTOCOL_ZIGBEE,
        .matter_certified = false,
        .requires_hub = true,
        .vendor_id = 0x1001U,
    };

    /* Vendor B — Wi-Fi cloud camera */
    const iot_vendor_device_t dev_b_cam = {
        .vendor_name = "VendorB",
        .device_name = "Wi-Fi Door Cam",
        .device_class = IOT_DEVICE_CAMERA,
        .native_protocol = IOT_PROTOCOL_WIFI,
        .matter_certified = false,
        .requires_hub = true,
        .vendor_id = 0x2002U,
    };

    /* Vendor C — Matter-over-Thread lock */
    const iot_vendor_device_t dev_c_lock = {
        .vendor_name = "VendorC",
        .device_name = "Matter Smart Lock",
        .device_class = IOT_DEVICE_LOCK,
        .native_protocol = IOT_PROTOCOL_THREAD,
        .matter_certified = true,
        .requires_hub = false,
        .vendor_id = 0x3003U,
    };

    /* Vendor D — Matter-over-Wi-Fi thermostat */
    const iot_vendor_device_t dev_d_tstat = {
        .vendor_name = "VendorD",
        .device_name = "Matter Thermostat",
        .device_class = IOT_DEVICE_THERMOSTAT,
        .native_protocol = IOT_PROTOCOL_WIFI,
        .matter_certified = true,
        .requires_hub = false,
        .vendor_id = 0x4004U,
    };

    /* Vendor E — BLE-only sensor (pre-Matter) */
    const iot_vendor_device_t dev_e_sensor = {
        .vendor_name = "VendorE",
        .device_name = "BLE Temp Sensor",
        .device_class = IOT_DEVICE_SENSOR,
        .native_protocol = IOT_PROTOCOL_BLE,
        .matter_certified = false,
        .requires_hub = true,
        .vendor_id = 0x5005U,
    };

    const iot_vendor_device_t *list[] = {
        &dev_a_bulb, &dev_b_cam, &dev_c_lock, &dev_d_tstat, &dev_e_sensor
    };

    for (size_t i = 0U; i < sizeof(list) / sizeof(list[0]); ++i) {
        st = iot_ecosystem_add_device(eco, list[i]);
        if (st != MTT_OK) {
            return st;
        }
    }

    return MTT_OK;
}

/**
 * @brief   Parse optional --export-gui flag for JSON export path
 *
 * @param[in]  argc        Argument count from main()
 * @param[in]  argv        Argument vector
 * @param[out] export_path Receives path if flag present; else NULL
 *
 * @caller  main()
 */
static void module1_parse_args(int argc, char **argv, const char **export_path)
{
    *export_path = NULL;

    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--export-gui") == 0 && (i + 1) < argc) {
            *export_path = argv[i + 1];
            break;
        }
    }
}

/**
 * @brief   Module 1 lab entry point
 *
 * @param[in] argc  Command-line argument count
 * @param[in] argv  Optional: --export-gui <path> for HTML GUI JSON feed
 *
 * @return  0 on success, 1 on error
 *
 * @details Call graph:
 *          main()
 *            -> module1_build_demo_ecosystem()
 *            -> iot_ecosystem_print_inventory()
 *            -> iot_ecosystem_analyze()
 *            -> iot_protocol_print_comparison_table()
 *            -> iot_protocol_print_matter_rationale()
 *            -> matter_sdk_print_csa_ecosystem()
 *            -> matter_sdk_print_stack()
 *            -> wireshark_demo_print_filter_guide()
 *            -> wireshark_demo_print_frame_walkthrough()
 *            -> wireshark_demo_export_json() [optional]
 */
int main(int argc, char **argv)
{
    const char *export_path = NULL;
    module1_parse_args(argc, argv, &export_path);

    printf("=============================================================\n");
    printf(" Module 1: Introduction to IoT Connectivity & Matter\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    iot_ecosystem_t eco;
    if (module1_build_demo_ecosystem(&eco) != MTT_OK) {
        fprintf(stderr, "[ERR] Failed to build demo ecosystem.\n");
        return 1;
    }

    iot_ecosystem_print_inventory(&eco);

    iot_interop_score_t score;
    if (iot_ecosystem_analyze(&eco, &score) == MTT_OK) {
        printf("\n=== Interoperability Analysis ===\n");
        printf("Interop score:     %u%%\n", (unsigned)score.interoperability_percent);
        printf("Fragmentation:     %u%% (hub-locked devices)\n",
               (unsigned)score.fragmentation_index);
        printf("Matter bridges:    %s\n", score.matter_resolves_gaps ? "Yes" : "No");
        printf("Summary: %s\n", score.summary);
    }

    iot_protocol_print_matter_rationale();
    iot_protocol_print_comparison_table();
    matter_sdk_print_csa_ecosystem();
    matter_sdk_print_stack();
    wireshark_demo_print_filter_guide();
    wireshark_demo_print_frame_walkthrough();

    if (export_path != NULL) {
        if (wireshark_demo_export_json(export_path) == MTT_OK) {
            printf("\n[OK] Exported Wireshark GUI data -> %s\n", export_path);
        } else {
            fprintf(stderr, "[ERR] JSON export failed: %s\n", export_path);
            return 1;
        }
    }

    printf("\n[OK] Module 1 lab complete. Open docs/modules/module1/index.html for GUI.\n");
    return 0;
}
