/**
 * @file    iot_ecosystem.c
 * @brief   Multi-vendor smart home ecosystem implementation
 * @req     MAT-REQ-001, MAT-REQ-004
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module1/iot_ecosystem.h"
#include "module1/protocol_compare.h"

#include <stdio.h>
#include <string.h>

/**
 * @brief   Initialize an empty smart home ecosystem container
 *
 * @see     iot_ecosystem.h
 */
mtt_status_t iot_ecosystem_init(iot_ecosystem_t *eco, const char *name)
{
    if (eco == NULL || name == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    /* Clear aggregate counters and device table */
    memset(eco, 0, sizeof(*eco));
    (void)strncpy(eco->name, name, sizeof(eco->name) - 1U);
    eco->name[sizeof(eco->name) - 1U] = '\0';

    return MTT_OK;
}

/**
 * @brief   Register a vendor device into the ecosystem model
 *
 * @see     iot_ecosystem.h
 */
mtt_status_t iot_ecosystem_add_device(iot_ecosystem_t *eco,
                                      const iot_vendor_device_t *device)
{
    if (eco == NULL || device == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    if (eco->device_count >= IOT_MAX_DEVICES) {
        return MTT_ERR_INVALID_ARG;
    }

    /* Deep-copy device record into next free slot */
    eco->devices[eco->device_count] = *device;
    eco->device_count++;

    /* Maintain running totals for analyze() */
    if (device->requires_hub) {
        eco->hub_locked++;
    }
    if (device->matter_certified) {
        eco->matter_ready++;
    }

    return MTT_OK;
}

/**
 * @brief   Analyze interoperability across registered vendor devices
 *
 * @details Fragmentation index rises with hub-locked devices. Matter-certified
 *          devices increase interoperability score because they share an IP-based
 *          application layer (CSA Matter clusters).
 *
 * @see     iot_ecosystem.h
 */
mtt_status_t iot_ecosystem_analyze(const iot_ecosystem_t *eco,
                                   iot_interop_score_t *score)
{
    if (eco == NULL || score == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    memset(score, 0, sizeof(*score));

    if (eco->device_count == 0U) {
        (void)strncpy(score->summary, "No devices registered.", sizeof(score->summary) - 1U);
        return MTT_OK;
    }

    /*
     * Training formula:
     *   fragmentation = hub_locked / device_count * 100
     *   interoperability = matter_ready / device_count * 100
     */
    const size_t n = eco->device_count;
    score->fragmentation_index = (uint8_t)((eco->hub_locked * 100U) / n);
    score->interoperability_percent = (uint8_t)((eco->matter_ready * 100U) / n);
    score->matter_resolves_gaps = (eco->matter_ready > 0U) && (eco->hub_locked > 0U);

    (void)snprintf(score->summary, sizeof(score->summary),
                   "%zu devices: %zu Matter-ready, %zu hub-locked. "
                   "Matter provides unified IP application layer over Thread/Wi-Fi/Ethernet.",
                   n, eco->matter_ready, eco->hub_locked);

    return MTT_OK;
}

/**
 * @brief   Print human-readable ecosystem inventory to stdout
 *
 * @see     iot_ecosystem.h
 */
void iot_ecosystem_print_inventory(const iot_ecosystem_t *eco)
{
    if (eco == NULL) {
        return;
    }

    printf("\n=== Smart Home Ecosystem: %s ===\n", eco->name);
    printf("%-4s %-12s %-20s %-10s %-8s %-6s %-6s\n",
           "#", "Vendor", "Device", "Class", "Protocol", "Matter", "Hub?");

    for (size_t i = 0U; i < eco->device_count; ++i) {
        const iot_vendor_device_t *d = &eco->devices[i];
        printf("%-4zu %-12s %-20s %-10s %-8s %-6s %-6s\n",
               i + 1U,
               d->vendor_name,
               d->device_name,
               iot_device_class_name(d->device_class),
               iot_protocol_name(d->native_protocol),
               d->matter_certified ? "Yes" : "No",
               d->requires_hub ? "Yes" : "No");
    }
}
