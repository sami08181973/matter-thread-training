/**
 * @file    module2_lab_main.c
 * @brief   Module 2 hands-on lab — Matter Architecture & Smart Lighting design
 * @details Architecture walkthrough, transport selection, smart lighting system
 *          design with virtual ESP32 (cloud simulator) or physical ESP32 path.
 *
 * @req     MAT-REQ-005, MAT-REQ-006, MAT-REQ-007, MAT-REQ-014
 * @module  Module 2
 * @caller  (entry point) main()
 * @callee  smart_lighting_system.c, matter_transport_select.c,
 *          matter_architecture_walkthrough.c, mtt_core (interaction/clusters)
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module2/matter_architecture_walkthrough.h"
#include "module2/matter_transport_select.h"
#include "module2/smart_lighting_system.h"

#include <stdio.h>
#include <stdbool.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_gpio.h"
#include "mtt_cloud_config.h"
#endif

/**
 * @brief   Optional cloud virtual ESP32 connect for demonstration
 *
 * @return  MTT_OK if connected or cloud disabled; error otherwise
 *
 * @caller  main()
 * @callee  mtt_cloud_config_load(), vhw_gpio_init()
 */
static mtt_status_t module2_connect_virtual_esp32(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);

    printf("\n[Virtual ESP32] Connecting %s to %s:%u ...\n",
           cfg.vhw.device_id, cfg.vhw.host, (unsigned)cfg.vhw.port);

    mtt_status_t st = vhw_gpio_init(&cfg.vhw);
    if (st == MTT_OK) {
        printf("[Virtual ESP32] GPIO backend ready (cloud simulator).\n");
    }
    return st;
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for virtual ESP32 demo.\n");
    return MTT_OK;
#endif
}

/**
 * @brief   Module 2 lab entry point
 *
 * @return  0 on success, 1 on failure
 */
int main(void)
{
    printf("=============================================================\n");
    printf(" Module 2: Matter Architecture & Device Model\n");
    printf(" Smart Lighting System Design Lab\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_architecture_print_data_model();
    matter_architecture_print_attribute_model();
    matter_architecture_print_component_checklist();
    matter_transport_print_architecture();

    /* Transport selection for mains-powered Matter-over-Thread bulb */
    matter_transport_profile_t profile = {
        .mains_powered    = true,
        .needs_mesh_relay = false,
        .bandwidth_high   = false,
    };
    matter_transport_choice_t transport_choice;
    if (matter_transport_select(&profile, &transport_choice) == MTT_OK) {
        printf("\n=== Transport Selection ===\n");
        printf("  Operational  : %s\n", matter_transport_name(transport_choice.operational));
        printf("  Commissioning: %s\n", matter_transport_name(transport_choice.commissioning));
        printf("  Rationale    : %s\n", transport_choice.rationale);
    }

    smart_lighting_system_t lighting;
    if (smart_lighting_system_design(&lighting, SMART_LIGHT_NODE_ID_DEFAULT,
                                     transport_choice.operational) != MTT_OK) {
        fprintf(stderr, "[ERR] Smart lighting design failed.\n");
        return 1;
    }

    smart_lighting_print_hierarchy(&lighting);
    (void)smart_lighting_identify_components(&lighting);

    /* Hands-on: invoke On, set level 200, then Off */
    printf("\n=== Hands-On: Interaction Model ===\n");
    if (smart_lighting_set_on_off(&lighting, true) == MTT_OK) {
        printf("[OK] Invoke On — On/Off cluster command\n");
    }
    if (smart_lighting_set_level(&lighting, 200U) == MTT_OK) {
        printf("[OK] Write CurrentLevel = 200 (dimmed)\n");
    }
    if (smart_lighting_set_on_off(&lighting, false) == MTT_OK) {
        printf("[OK] Invoke Off — On/Off cluster command\n");
    }

    if (module2_connect_virtual_esp32() != MTT_OK) {
        fprintf(stderr, "[WARN] Virtual ESP32 not connected (start cloud simulator).\n");
    }

    printf("\n[OK] Module 2 lab complete.\n");
    printf("     HTML GUI: docs/modules/module2/index.html\n");
    printf("     Virtual HW: http://localhost:8080/health (no physical ESP32 required)\n");
    return 0;
}
