/**
 * @file    test_module4_custom_cluster.c
 * @brief   Unit tests for Module 4 — custom clusters & extended app
 * @req     MAT-REQ-012, MAT-REQ-013, MAT-REQ-015
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_extended_app.h"
#include "module4/matter_custom_capability.h"
#include "module4/matter_platform_map.h"
#include "module4/matter_build_config.h"

#include <stdio.h>
#include <assert.h>

static int test_extended_app_init(void)
{
    matter_extended_app_t app;

    assert(matter_extended_app_init(&app, MATTER_EXTENDED_NODE_ID_DEFAULT,
                                    MATTER_PLATFORM_ESP32) == MTT_OK);
    assert(app.cluster_count == 3U);
    assert(!app.custom_capability_enabled);

    printf("[PASS] test_extended_app_init\n");
    return 0;
}

static int test_custom_cluster_capability(void)
{
    matter_extended_app_t app;
    uint32_t counter = 0U;

    assert(matter_extended_app_init(&app, 0xABCDULL, MATTER_PLATFORM_CLOUD_VHW) == MTT_OK);
    assert(matter_custom_capability_lab_run(&app) == MTT_OK);
    assert(app.custom_capability_enabled);
    assert(app.cluster_count == 4U);

    assert(matter_custom_capability_increment(&app) == MTT_OK);
    assert(matter_custom_capability_read_counter(&app, &counter) == MTT_OK);
    assert(counter == 1U);

    printf("[PASS] test_custom_cluster_capability\n");
    return 0;
}

static int test_platform_build_profiles(void)
{
    matter_build_profile_t esp;
    matter_build_profile_t nrf;
    matter_platform_profile_t profile;

    assert(matter_platform_select_build_profile(MATTER_PLATFORM_ESP32, &esp) == MTT_OK);
    assert(esp.build_system == MATTER_BUILD_IDF_PY);

    assert(matter_platform_select_build_profile(MATTER_PLATFORM_NRF52840, &nrf) == MTT_OK);
    assert(nrf.build_system == MATTER_BUILD_WEST);

    assert(matter_platform_get_profile(MATTER_PLATFORM_ESP32, &profile) == MTT_OK);
    assert(matter_build_run_pipeline(&esp) == MTT_OK);

    printf("[PASS] test_platform_build_profiles\n");
    return 0;
}

int main(void)
{
    int failures = 0;
    failures += test_extended_app_init();
    failures += test_custom_cluster_capability();
    failures += test_platform_build_profiles();
    return (failures == 0) ? 0 : 1;
}
