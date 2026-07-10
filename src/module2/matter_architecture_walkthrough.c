/**
 * @file    matter_architecture_walkthrough.c
 * @brief   Matter architecture walkthrough implementation
 * @req     MAT-REQ-005, MAT-REQ-007
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module2/matter_architecture_walkthrough.h"

#include <stdio.h>

static const matter_component_desc_t s_catalog[] = {
    { MATTER_COMPONENT_NODE, "NodeId", "Matter Node",
      "—", "Root device identity (64-bit), one per ESP32 / virtual device" },
    { MATTER_COMPONENT_ENDPOINT, "0x0001", "Lighting Endpoint",
      "Node", "Functional surface — dimmable light exposes clusters here" },
    { MATTER_COMPONENT_CLUSTER, "0x0006", "On/Off",
      "Endpoint 1", "Boolean on/off state and On/Off/Toggle commands" },
    { MATTER_COMPONENT_CLUSTER, "0x0008", "Level Control",
      "Endpoint 1", "Brightness 0–254, MoveToLevel commands" },
    { MATTER_COMPONENT_ATTRIBUTE, "0x0000", "OnOff",
      "Cluster 0x0006", "bool — current lamp power state" },
    { MATTER_COMPONENT_ATTRIBUTE, "0x0000", "CurrentLevel",
      "Cluster 0x0008", "uint8 — current brightness level" },
    { MATTER_COMPONENT_COMMAND, "0x0001", "On",
      "Cluster 0x0006", "Invoke — turn light on" },
    { MATTER_COMPONENT_COMMAND, "0x0000", "Off",
      "Cluster 0x0006", "Invoke — turn light off" },
};

/**
 * @brief   Print full Matter data model hierarchy explanation
 */
void matter_architecture_print_data_model(void)
{
    printf("\n=== Matter Data Model Hierarchy ===\n");
    printf("  Node (1 per device)\n");
    printf("    └── Endpoint(s) — logical device surfaces (e.g. light, sensor)\n");
    printf("          └── Cluster(s) — protocol features (On/Off, Level, …)\n");
    printf("                ├── Attribute(s) — state (read / write / subscribe)\n");
    printf("                ├── Command(s)   — actions (invoke)\n");
    printf("                └── Event(s)    — asynchronous notifications\n");
}

/**
 * @brief   Print attribute model
 */
void matter_architecture_print_attribute_model(void)
{
    printf("\n=== Matter Attribute Model ===\n");
    printf("  Types : bool, uint8/16/32, int16, float, string\n");
    printf("  Access: Read | Write | ReadWrite (per cluster specification)\n");
    printf("  Subscribe: controller receives reports on change (interaction model)\n");
    printf("  Training API: matter_attribute_set() / matter_attribute_get()\n");
}

/**
 * @brief   Get static component catalog
 */
const matter_component_desc_t *matter_architecture_get_catalog(size_t *count)
{
    if (count != NULL) {
        *count = sizeof(s_catalog) / sizeof(s_catalog[0]);
    }
    return s_catalog;
}

/**
 * @brief   Print component identification checklist
 */
void matter_architecture_print_component_checklist(void)
{
    size_t n = 0U;
    const matter_component_desc_t *cat = matter_architecture_get_catalog(&n);

    printf("\n=== Identify Matter Components (Smart Light) ===\n");
    printf("%-12s %-10s %-18s %-14s %s\n", "Kind", "ID", "Name", "Parent", "Role");

    for (size_t i = 0U; i < n; ++i) {
        const char *kind = "Other";
        switch (cat[i].kind) {
        case MATTER_COMPONENT_NODE:      kind = "Node"; break;
        case MATTER_COMPONENT_ENDPOINT:  kind = "Endpoint"; break;
        case MATTER_COMPONENT_CLUSTER:   kind = "Cluster"; break;
        case MATTER_COMPONENT_ATTRIBUTE: kind = "Attribute"; break;
        case MATTER_COMPONENT_COMMAND:   kind = "Command"; break;
        default: break;
        }
        printf("%-12s %-10s %-18s %-14s %s\n",
               kind, cat[i].id_hex, cat[i].name, cat[i].parent, cat[i].description);
    }
}
