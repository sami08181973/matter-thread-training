/**
 * @file    matter_build_config.c
 * @brief   Matter firmware build pipeline simulation
 * @req     MAT-REQ-013
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_build_config.h"

#include <stdio.h>

static const char *matter_build_step_name(matter_build_step_t step)
{
    switch (step) {
    case MATTER_BUILD_STEP_CONFIGURE: return "Configure";
    case MATTER_BUILD_STEP_COMPILE:   return "Compile";
    case MATTER_BUILD_STEP_LINK:      return "Link";
    case MATTER_BUILD_STEP_FLASH:     return "Flash";
    case MATTER_BUILD_STEP_MONITOR:   return "Monitor";
    case MATTER_BUILD_STEP_DONE:      return "Done";
    default:                          return "Unknown";
    }
}

void matter_build_print_steps(const matter_build_profile_t *profile)
{
    if (profile == NULL) {
        return;
    }

    printf("\n=== Build Profile ===\n");
    printf("  Platform : %s\n", matter_platform_name(profile->platform));
    printf("  Build    : %s\n", matter_build_system_name(profile->build_system));
    printf("  Target   : %s\n", profile->target_chip);
    printf("  SDK Path : %s\n", profile->sdk_path);
    printf("  Steps    : Configure → Compile → Link → Flash → Monitor\n");
}

mtt_status_t matter_build_run_pipeline(const matter_build_profile_t *profile)
{
    static const matter_build_step_t steps[] = {
        MATTER_BUILD_STEP_CONFIGURE,
        MATTER_BUILD_STEP_COMPILE,
        MATTER_BUILD_STEP_LINK,
        MATTER_BUILD_STEP_FLASH,
        MATTER_BUILD_STEP_MONITOR,
        MATTER_BUILD_STEP_DONE
    };

    if (profile == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    matter_build_print_steps(profile);

    printf("\n=== Build Pipeline (simulated) ===\n");
    for (size_t i = 0U; i < sizeof(steps) / sizeof(steps[0]); ++i) {
        printf("  [%zu] %s", i + 1U, matter_build_step_name(steps[i]));

        if (steps[i] == MATTER_BUILD_STEP_CONFIGURE) {
            printf(" — %s", matter_build_system_name(profile->build_system));
        }
        if (steps[i] == MATTER_BUILD_STEP_FLASH && profile->cloud_fallback) {
            printf(" — skipped (cloud virtual HW, run native binary)");
        }
        printf("\n");
    }

    printf("[OK] Build pipeline complete for %s\n", profile->target_chip);
    return MTT_OK;
}
