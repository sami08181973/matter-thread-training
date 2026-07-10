/**
 * @file    matter_interaction_lab.c
 * @brief   Post-commission Interaction Model lab — commands, attributes, events
 * @req     MAT-REQ-007, MAT-REQ-018
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module3/matter_interaction_lab.h"
#include "module3/matter_commissioning_types.h"

#include "matter/matter_interaction.h"

#include <stdio.h>

mtt_status_t matter_interaction_lab_run(smart_plug_system_t *plug)
{
    bool on_state = false;
    mtt_status_t st;

    if (plug == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Interaction Model Lab (Smart Plug) ===\n");

    printf("[%s] Invoke On — cluster 0x0006 command On\n",
           matter_interaction_action_name(MATTER_INTERACTION_INVOKE));
    st = smart_plug_set_on_off(plug, true);
    if (st != MTT_OK) {
        return st;
    }

    printf("[%s] Read OnOff attribute 0x0000\n",
           matter_interaction_action_name(MATTER_INTERACTION_READ));
    st = smart_plug_read_on_off(plug, &on_state);
    if (st != MTT_OK || !on_state) {
        return (st != MTT_OK) ? st : MTT_ERR_CLUSTER;
    }
    printf("  → OnOff = true\n");

    printf("[%s] Subscribe OnOff — training stub (report on change)\n",
           matter_interaction_action_name(MATTER_INTERACTION_SUBSCRIBE));
    matter_interaction_request_t sub_req = {
        .action       = MATTER_ACTION_SUBSCRIBE,
        .endpoint_id  = SMART_PLUG_ENDPOINT_ID,
        .cluster_id   = MATTER_CLUSTER_ID_ON_OFF,
        .attribute_id = 0x0000U
    };
    st = matter_interaction_dispatch(&plug->node, &sub_req, NULL, NULL);
    if (st != MTT_OK) {
        return st;
    }

    printf("[%s] Invoke Off — cluster command exchange complete\n",
           matter_interaction_action_name(MATTER_INTERACTION_INVOKE));
    st = smart_plug_set_on_off(plug, false);
    if (st != MTT_OK) {
        return st;
    }

    st = smart_plug_read_on_off(plug, &on_state);
    if (st != MTT_OK || on_state) {
        return (st != MTT_OK) ? st : MTT_ERR_CLUSTER;
    }
    printf("  → OnOff = false\n");

    printf("[OK] Interaction model lab — Read, Invoke, Subscribe demonstrated\n");
    return MTT_OK;
}
