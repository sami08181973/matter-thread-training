/**
 * @file    matter_thread_network.c
 * @brief   Connect Matter IoT devices on Thread network
 * @req     MAT-REQ-025, MAT-REQ-035, MAT-REQ-036
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module6/matter_thread_network.h"

#include <stdio.h>
#include <string.h>

static const thread_matter_device_join_t s_iot_devices[] = {
    { "Matter-SmartLight",  { 0xAA, 0xBB, 0xCC, 0xDD, 0x01, 0x02, 0x03, 0x01 },
      THREAD_ROLE_END_DEVICE, 1U },
    { "Matter-SmartPlug",   { 0xAA, 0xBB, 0xCC, 0xDD, 0x01, 0x02, 0x03, 0x02 },
      THREAD_ROLE_END_DEVICE, 1U },
    { "Matter-TempSensor",  { 0xAA, 0xBB, 0xCC, 0xDD, 0x01, 0x02, 0x03, 0x03 },
      THREAD_ROLE_END_DEVICE, 1U },
    { "Matter-Relay-REED",  { 0xAA, 0xBB, 0xCC, 0xDD, 0x01, 0x02, 0x03, 0x04 },
      THREAD_ROLE_REED, 0U },
};

mtt_status_t matter_thread_network_create_iot_mesh(thread_network_formation_t *form)
{
    mtt_status_t st;

    if (form == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    st = thread_network_formation_create(form);
    if (st != MTT_OK) {
        return st;
    }

    return thread_network_formation_start(form);
}

mtt_status_t matter_thread_network_connect_devices(thread_network_formation_t *form)
{
    if (form == NULL || !form->running) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Connect Matter IoT Devices to Thread Network ===\n");

    for (size_t i = 0U; i < sizeof(s_iot_devices) / sizeof(s_iot_devices[0]); ++i) {
        mtt_status_t st = thread_network_formation_join_device(form, &s_iot_devices[i]);
        if (st != MTT_OK) {
            return st;
        }
    }

    printf("[OK] %zu Matter-enabled IoT devices on Thread mesh\n",
           sizeof(s_iot_devices) / sizeof(s_iot_devices[0]));
    return MTT_OK;
}
