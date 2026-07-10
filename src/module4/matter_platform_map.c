/**
 * @file    matter_platform_map.c
 * @brief   ESP32 / nRF platform mapping implementation
 * @req     MAT-REQ-012, MAT-REQ-013
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_platform_map.h"

#include <stdio.h>
#include <string.h>

mtt_status_t matter_platform_get_profile(matter_embedded_platform_t platform,
                                         matter_platform_profile_t *out)
{
    if (out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(out, 0, sizeof(*out));
    out->platform = platform;

    switch (platform) {
    case MATTER_PLATFORM_ESP32:
        out->sdk_name           = "ESP-IDF + esp-matter";
        out->build_cmd          = "idf.py set-target esp32c3 && idf.py build";
        out->matter_example     = "esp-matter/examples/light";
        out->primary_transport  = "Wi-Fi / BLE commissioning";
        out->vscode_extension   = "espressif.esp-idf-extension";
        break;
    case MATTER_PLATFORM_NRF52840:
        out->sdk_name           = "nRF Connect SDK + Matter";
        out->build_cmd          = "west build -b nrf52840dk_nrf52840";
        out->matter_example     = "nrf/samples/matter/light_switch";
        out->primary_transport  = "Thread (802.15.4 mesh)";
        out->vscode_extension   = "nordic-semiconductor.nrf-connect";
        break;
    case MATTER_PLATFORM_CLOUD_VHW:
        out->sdk_name           = "MTT Portable C Reference";
        out->build_cmd          = "cmake -B build -G Ninja && cmake --build build";
        out->matter_example     = "mtt_reference_app / mtt_module4_lab";
        out->primary_transport  = "HTTP cloud simulator";
        out->vscode_extension   = "ms-vscode.cpptools";
        break;
    default:
        return MTT_ERR_INVALID_ARG;
    }

    return MTT_OK;
}

void matter_platform_print_comparison(void)
{
    matter_platform_profile_t esp;
    matter_platform_profile_t nrf;
    matter_platform_profile_t cloud;

    (void)matter_platform_get_profile(MATTER_PLATFORM_ESP32, &esp);
    (void)matter_platform_get_profile(MATTER_PLATFORM_NRF52840, &nrf);
    (void)matter_platform_get_profile(MATTER_PLATFORM_CLOUD_VHW, &cloud);

    printf("\n=== ESP32 vs nRF vs Cloud Virtual Hardware ===\n");
    printf("%-12s %-28s %-28s %s\n", "Platform", "SDK", "Build", "Example");
    printf("%-12s %-28s %-28s %s\n", "ESP32", esp.sdk_name, esp.build_cmd, esp.matter_example);
    printf("%-12s %-28s %-28s %s\n", "nRF52840", nrf.sdk_name, nrf.build_cmd, nrf.matter_example);
    printf("%-12s %-28s %-28s %s\n", "Cloud VHW", cloud.sdk_name, cloud.build_cmd, cloud.matter_example);
}

mtt_status_t matter_platform_select_build_profile(matter_embedded_platform_t platform,
                                                  matter_build_profile_t *out)
{
    if (out == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(out, 0, sizeof(*out));
    out->platform = platform;

    switch (platform) {
    case MATTER_PLATFORM_ESP32:
        out->build_system   = MATTER_BUILD_IDF_PY;
        out->target_chip    = "esp32c3";
        out->sdk_path       = "~/esp/esp-idf";
        out->cloud_fallback = false;
        break;
    case MATTER_PLATFORM_NRF52840:
        out->build_system   = MATTER_BUILD_WEST;
        out->target_chip    = "nrf52840";
        out->sdk_path       = "~/ncs";
        out->cloud_fallback = false;
        break;
    case MATTER_PLATFORM_CLOUD_VHW:
        out->build_system   = MATTER_BUILD_CMAKE;
        out->target_chip    = "native/host";
        out->sdk_path       = "matter-thread-training";
        out->cloud_fallback = true;
        break;
    default:
        return MTT_ERR_INVALID_ARG;
    }

    return MTT_OK;
}
