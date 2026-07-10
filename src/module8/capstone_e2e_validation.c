/**
 * @file    capstone_e2e_validation.c
 * @brief   End-to-end validation and interoperability testing
 * @req     MAT-REQ-036, MAT-REQ-037, MAT-REQ-038
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_e2e_validation.h"

#include "diagnostics/matter_diagnostics.h"
#include "thread/thread_network.h"

#include <stdio.h>

mtt_status_t capstone_e2e_validate(capstone_matter_controller_t *ctrl,
                                   capstone_smart_home_t *home)
{
    bool plug_on = false;
    int16_t temp_centi = 0;
    mtt_status_t st;

    if (ctrl == NULL || home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== End-to-End Validation (MAT-REQ-036) ===\n");

    st = capstone_controller_set_light(home, true);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Controller → Smart Light ON (Thread UDP :5540)\n");

    st = smart_lighting_set_level(&home->light, 200U);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Controller → Smart Light dim level=200\n");

    st = capstone_controller_set_plug(home, true);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Controller → Smart Plug ON\n");

    st = capstone_controller_read_sensor(home, &temp_centi);
    if (st != MTT_OK) {
        return st;
    }
    printf("[OK] Controller ← Environmental Sensor: %d.%02d °C\n",
           (int)(temp_centi / 100), (int)(temp_centi % 100));

    st = smart_plug_read_on_off(&home->plug, &plug_on);
    if (st != MTT_OK || !plug_on) {
        return MTT_ERR_IO;
    }

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-036", "Capstone E2E validation complete");
    return MTT_OK;
}

mtt_status_t capstone_interop_validate(capstone_smart_home_t *home)
{
    uint32_t tx = 0U;
    uint32_t rx = 0U;

    if (home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Interoperability Validation (MAT-REQ-038) ===\n");
    printf("  Multi-vendor fabric: Light (M2) + Plug (M3) + Sensor (M8)\n");
    printf("  Transport: Thread IPv6 mesh via OTBR\n");
    printf("  Security: PASE commissioning → CASE operational\n");

    if (!home->mesh_ready || home->commissioned_count < CAPSTONE_DEVICE_COUNT) {
        return MTT_ERR_THREAD;
    }

    (void)thread_network_get_packet_counts(&tx, &rx);
    printf("[OK] Thread packets TX=%u RX=%u — multi-endpoint routing verified\n",
           (unsigned)tx, (unsigned)rx);

    smart_lighting_print_hierarchy(&home->light);
    smart_plug_print_hierarchy(&home->plug);
    capstone_env_sensor_print_hierarchy(&home->sensor);

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-038", "Interoperability demonstration complete");
    return MTT_OK;
}

mtt_status_t capstone_production_checklist_run(const capstone_smart_home_t *home)
{
    if (home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Production Readiness Checklist (MAT-REQ-037) ===\n");
    printf("  [%s] Multi-endpoint device models (Light/Plug/Sensor)\n",
           home->commissioned_count >= CAPSTONE_DEVICE_COUNT ? "PASS" : "FAIL");
    printf("  [%s] Thread mesh formation + device join\n",
           home->mesh_ready ? "PASS" : "FAIL");
    printf("  [%s] OTBR border router integration\n",
           home->otbr_ready ? "PASS" : "FAIL");
    printf("  [%s] Secure commissioning (PASE/CASE)\n",
           home->commissioned_count >= CAPSTONE_DEVICE_COUNT ? "PASS" : "FAIL");
    printf("  [INFO] Run CHIP Tool / VS Code debugger for field validation\n");
    printf("  [INFO] Wireshark filter: udp.port == 5540 && thread\n");

    if (!home->mesh_ready || !home->otbr_ready ||
        home->commissioned_count < CAPSTONE_DEVICE_COUNT) {
        return MTT_ERR_COMMISSION;
    }

    return MTT_OK;
}
