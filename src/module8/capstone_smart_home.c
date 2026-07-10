/**
 * @file    capstone_smart_home.c
 * @brief   Integrated smart home system implementation
 * @req     MAT-REQ-035, MAT-REQ-037
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_smart_home.h"

#include "module2/matter_architecture_types.h"
#include "module6/matter_thread_network.h"
#include "module6/thread_otbr_operations.h"

#include <stdio.h>
#include <string.h>

mtt_status_t capstone_smart_home_init(capstone_smart_home_t *home)
{
    mtt_status_t st;

    if (home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(home, 0, sizeof(*home));

    st = smart_lighting_system_design(&home->light, CAPSTONE_NODE_ID_LIGHT,
                                      MATTER_TRANSPORT_THREAD);
    if (st != MTT_OK) {
        return st;
    }

    st = smart_plug_system_design(&home->plug, CAPSTONE_NODE_ID_PLUG);
    if (st != MTT_OK) {
        return st;
    }

    st = capstone_env_sensor_design(&home->sensor, CAPSTONE_NODE_ID_SENSOR);
    if (st != MTT_OK) {
        return st;
    }

    printf("[OK] Smart home devices designed — Light + Plug + Environmental Sensor\n");
    return MTT_OK;
}

mtt_status_t capstone_smart_home_start_thread(capstone_smart_home_t *home)
{
    mtt_status_t st;

    if (home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = matter_thread_network_create_iot_mesh(&home->thread);
    if (st != MTT_OK) {
        return st;
    }
    home->mesh_ready = true;

    st = matter_thread_network_connect_devices(&home->thread);
    if (st != MTT_OK) {
        return st;
    }

    st = thread_otbr_operations_lab_run(&home->thread);
    if (st != MTT_OK) {
        return st;
    }
    home->otbr_ready = true;

    printf("[OK] Thread mesh + OTBR ready — %zu devices joined\n",
           home->thread.joined_devices);
    return MTT_OK;
}

void capstone_smart_home_print_architecture(const capstone_smart_home_t *home)
{
    if (home == NULL) {
        return;
    }

    printf("\n=== Capstone Smart Home Architecture (MAT-REQ-035) ===\n");
    printf("  Matter Controller (CHIP Tool / Mobile / Cloud)\n");
    printf("       │ CASE over UDP :5540\n");
    printf("       ▼\n");
    printf("  Raspberry Pi OTBR (eth0 ⇄ wpan0) — NAT64, DNS-SD\n");
    printf("       │ Thread IPv6 fd00::/64\n");
    printf("       ├── Smart Light   (Node 0x%016llX) — On/Off + Level\n",
           (unsigned long long)CAPSTONE_NODE_ID_LIGHT);
    printf("       ├── Smart Plug    (Node 0x%016llX) — On/Off\n",
           (unsigned long long)CAPSTONE_NODE_ID_PLUG);
    printf("       └── Env Sensor    (Node 0x%016llX) — Temperature\n",
           (unsigned long long)CAPSTONE_NODE_ID_SENSOR);
    printf("  Mesh: %s | OTBR: %s | Commissioned: %zu/%u\n",
           home->mesh_ready ? "running" : "idle",
           home->otbr_ready ? "active" : "idle",
           home->commissioned_count, (unsigned)CAPSTONE_DEVICE_COUNT);
}
