/**
 * @file    matter_extended_app.c
 * @brief   Extended Matter application with standard + custom clusters
 * @req     MAT-REQ-012, MAT-REQ-014, MAT-REQ-015
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module4/matter_extended_app.h"

#include "matter/matter_cluster_std.h"
#include "matter/matter_cluster_custom.h"

#include <stdio.h>

mtt_status_t matter_extended_app_init(matter_extended_app_t *app,
                                      uint64_t node_id,
                                      matter_embedded_platform_t platform)
{
    mtt_status_t st;

    if (app == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    for (size_t i = 0U; i < MATTER_EXTENDED_MAX_CLUSTERS; ++i) {
        app->clusters[i] = (matter_cluster_t){0};
    }
    app->cluster_count             = 0U;
    app->platform                  = platform;
    app->custom_capability_enabled = false;

    st = matter_node_init(&app->node, node_id);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_cluster_on_off_create(&app->clusters[app->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    app->cluster_count++;

    st = matter_cluster_level_control_create(&app->clusters[app->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    app->cluster_count++;

    st = matter_cluster_temp_measurement_create(&app->clusters[app->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    app->cluster_count++;

    app->endpoint.id            = MATTER_EXTENDED_ENDPOINT_ID;
    app->endpoint.device_type   = 0x0100U;
    app->endpoint.clusters      = app->clusters;
    app->endpoint.cluster_count = app->cluster_count;

    return matter_node_add_endpoint(&app->node, &app->endpoint);
}

mtt_status_t matter_extended_app_enable_custom_capability(matter_extended_app_t *app)
{
    mtt_status_t st;

    if (app == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    if (app->custom_capability_enabled) {
        return MTT_OK;
    }

    if (app->cluster_count >= MATTER_EXTENDED_MAX_CLUSTERS) {
        return MTT_ERR_INVALID_ARG;
    }

    st = matter_cluster_custom_create(&app->clusters[app->cluster_count]);
    if (st != MTT_OK) {
        return st;
    }
    app->cluster_count++;
    app->endpoint.cluster_count = app->cluster_count;
    app->custom_capability_enabled = true;

    printf("[M4] Custom capability enabled — vendor cluster 0xFFF1FC00 (TrainingCounter)\n");
    return MTT_OK;
}

void matter_extended_app_print_firmware_tree(const matter_extended_app_t *app)
{
    if (app == NULL) {
        return;
    }

    printf("\n=== Extended Matter Application ===\n");
    printf("Platform: %s\n", matter_platform_name(app->platform));
    printf("Node 0x%016llX\n", (unsigned long long)app->node.node_id);
    printf("  Endpoint %u — On/Off Light + extensions\n", (unsigned)app->endpoint.id);

    for (size_t c = 0U; c < app->endpoint.cluster_count; ++c) {
        const matter_cluster_t *cl = &app->endpoint.clusters[c];
        printf("    Cluster 0x%08X — %s\n", (unsigned)cl->id, cl->name);
        for (size_t a = 0U; a < cl->attr_count; ++a) {
            printf("      Attribute 0x%08X — %s\n",
                   (unsigned)cl->attributes[a].id, cl->attributes[a].name);
        }
    }

    if (app->custom_capability_enabled) {
        printf("  [Custom] TrainingCounter attr + ResetCounter cmd + Rollover event\n");
    }
}
