/**
 * @file    module5_lab_main.c
 * @brief   Module 5 hands-on lab — Thread Protocol Fundamentals
 * @details Thread overview, mesh topology, roles, routing, OTBR, packet analyzer,
 *          resilient smart building mesh design (cloud virtual hardware).
 *
 * @req     MAT-REQ-019..026, MAT-REQ-035
 * @module  Module 5
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module5/thread_architecture_walkthrough.h"
#include "module5/smart_building_mesh.h"
#include "module5/thread_routing_lab.h"
#include "module5/thread_packet_analyzer.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_gpio.h"
#include "mtt_cloud_config.h"
#endif

static mtt_status_t module5_connect_cloud_vhw(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);

    printf("\n[Cloud VHW] Connecting %s to %s:%u (Thread device sim) ...\n",
           cfg.vhw.device_id, cfg.vhw.host, (unsigned)cfg.vhw.port);

    mtt_status_t st = vhw_gpio_init(&cfg.vhw);
    if (st == MTT_OK) {
        printf("[Cloud VHW] Virtual Thread end-device backend ready.\n");
    }
    return st;
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for cloud virtual hardware.\n");
    return MTT_OK;
#endif
}

int main(void)
{
    smart_building_mesh_t mesh;

    printf("=============================================================\n");
    printf(" Module 5: Thread Protocol Fundamentals\n");
    printf(" IPv6 Mesh · Roles · OTBR · Smart Building Design\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_diag_init(MTT_LOG_INFO, NULL);

    thread_architecture_print_overview();
    thread_architecture_print_ipv6_mesh();
    thread_architecture_print_roles();
    thread_architecture_print_otbr();
    thread_architecture_print_openthread_stack();

    if (smart_building_mesh_design(&mesh) != MTT_OK) {
        fprintf(stderr, "[ERR] Smart building mesh design failed.\n");
        return 1;
    }

    smart_building_mesh_print_design(&mesh);

    if (smart_building_mesh_start(&mesh) != MTT_OK) {
        fprintf(stderr, "[ERR] Mesh start failed.\n");
        return 1;
    }

    if (thread_routing_lab_run(&mesh.topology) != MTT_OK) {
        fprintf(stderr, "[ERR] Routing lab failed.\n");
        return 1;
    }

    if (smart_building_mesh_simulate_failover(&mesh, 2U) != MTT_OK) {
        fprintf(stderr, "[WARN] Failover simulation skipped.\n");
    } else {
        thread_topology_lab_print_tree(&mesh.topology);
    }

    thread_packet_analyzer_print_guide();
    thread_packet_analyzer_print_sample_capture();

    if (module5_connect_cloud_vhw() != MTT_OK) {
        fprintf(stderr, "[WARN] Cloud virtual hardware not connected.\n");
    }

    matter_diag_dump_network_state();

    printf("\n[OK] Module 5 lab complete.\n");
    printf("     HTML GUI: docs/modules/module5/index.html\n");
    printf("     Wireshark: python tools/module1_wireshark_demo.py --demo\n");
    printf("     Cloud VHW: http://localhost:8080/health\n");
    return 0;
}
