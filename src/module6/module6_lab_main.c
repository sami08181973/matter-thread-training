/**
 * @file    module6_lab_main.c
 * @brief   Module 6 hands-on lab — Thread Network Formation & Communication
 * @details Network creation, device joining, OTBR, IPv6 addressing,
 *          unicast/multicast, Matter IoT mesh, OpenThread CLI, cloud VHW.
 *
 * @req     MAT-REQ-020..026, MAT-REQ-035, MAT-REQ-036
 * @module  Module 6
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module6/thread_formation_walkthrough.h"
#include "module6/thread_ipv6_addressing.h"
#include "module6/matter_thread_network.h"
#include "module6/thread_communication_lab.h"
#include "module6/thread_otbr_operations.h"
#include "module6/thread_mesh_troubleshoot.h"
#include "module6/thread_openthread_cli.h"
#include "module5/thread_packet_analyzer.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_gpio.h"
#include "mtt_cloud_config.h"
#endif

static mtt_status_t module6_connect_cloud_vhw(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);

    printf("\n[Cloud VHW] Connecting %s to %s:%u ...\n",
           cfg.vhw.device_id, cfg.vhw.host, (unsigned)cfg.vhw.port);

    mtt_status_t st = vhw_gpio_init(&cfg.vhw);
    if (st == MTT_OK) {
        printf("[Cloud VHW] Virtual Thread/Matter device backend ready.\n");
    }
    return st;
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for cloud virtual hardware.\n");
    return MTT_OK;
#endif
}

int main(void)
{
    thread_network_formation_t form;

    printf("=============================================================\n");
    printf(" Module 6: Thread Network Formation & Communication\n");
    printf(" Network Creation · Join · OTBR · Unicast/Multicast\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_diag_init(MTT_LOG_INFO, NULL);

    thread_formation_print_network_creation();
    thread_formation_print_device_joining();
    thread_formation_print_communication_model();
    thread_formation_print_cloud_lab_setup();
    thread_ipv6_print_addressing_guide();
    thread_openthread_cli_print_commands();

    if (matter_thread_network_create_iot_mesh(&form) != MTT_OK) {
        fprintf(stderr, "[ERR] Thread network creation failed.\n");
        return 1;
    }

    thread_network_formation_print_status(&form);

    if (matter_thread_network_connect_devices(&form) != MTT_OK) {
        fprintf(stderr, "[ERR] Device join failed.\n");
        return 1;
    }

    thread_network_formation_print_status(&form);

    if (thread_otbr_operations_lab_run(&form) != MTT_OK) {
        fprintf(stderr, "[ERR] OTBR lab failed.\n");
        return 1;
    }

    if (thread_communication_lab_run(&form) != MTT_OK) {
        fprintf(stderr, "[ERR] Communication lab failed.\n");
        return 1;
    }

    if (thread_openthread_cli_simulate_session(&form) != MTT_OK) {
        fprintf(stderr, "[ERR] OpenThread CLI simulation failed.\n");
        return 1;
    }

    thread_mesh_troubleshoot_print_checklist();
    if (thread_mesh_troubleshoot_analyze(&form) != MTT_OK) {
        fprintf(stderr, "[WARN] Troubleshoot analysis reported issues.\n");
    }

    thread_packet_analyzer_print_guide();

    if (module6_connect_cloud_vhw() != MTT_OK) {
        fprintf(stderr, "[WARN] Cloud virtual hardware not connected.\n");
    }

    matter_diag_dump_network_state();

    printf("\n[OK] Module 6 lab complete.\n");
    printf("     HTML GUI: docs/modules/module6/index.html\n");
    printf("     Wireshark: python tools/module1_wireshark_demo.py --demo\n");
    printf("     Cloud VHW: http://localhost:8080/health\n");
    return 0;
}
