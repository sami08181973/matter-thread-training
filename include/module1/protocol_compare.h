/**
 * @file    protocol_compare.h
 * @brief   Protocol comparison matrix — Matter vs Zigbee, BLE, Wi-Fi
 * @details Training reference for MAT-REQ-002 interoperability landscape.
 *
 * @req     MAT-REQ-002, MAT-REQ-003
 * @module  Module 1
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#ifndef PROTOCOL_COMPARE_H
#define PROTOCOL_COMPARE_H

#include "module1/iot_connectivity_types.h"

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @struct iot_protocol_traits_t
 * @brief  Comparison attributes for one protocol row in the lab matrix
 */
typedef struct {
    iot_protocol_t protocol;
    const char    *name;
    const char    *layer;           /**< OSI / stack layer focus           */
    const char    *range;           /**< Typical indoor range description    */
    const char    *interop_model;   /**< Siloed vs IP-unified              */
    uint8_t        ip_native;       /**< 1 = native IPv6 end-to-end        */
    uint8_t        matter_role;     /**< 0=legacy, 1=transport, 2=app      */
} iot_protocol_traits_t;

/**
 * @brief   Resolve protocol enum to display string
 *
 * @param[in] proto  Protocol identifier
 *
 * @return  Static string name; "Unknown" if out of range
 *
 * @caller  iot_ecosystem.c :: iot_ecosystem_print_inventory()
 */
const char *iot_protocol_name(iot_protocol_t proto);

/**
 * @brief   Resolve device class enum to display string
 *
 * @param[in] cls  Device class
 *
 * @return  Static string name
 */
const char *iot_device_class_name(iot_device_class_t cls);

/**
 * @brief   Print full protocol comparison table (console lab output)
 *
 * @caller  module1_lab_main.c :: main()
 */
void iot_protocol_print_comparison_table(void);

/**
 * @brief   Explain why Matter was introduced (training narrative)
 *
 * @caller  module1_lab_main.c :: main()
 */
void iot_protocol_print_matter_rationale(void);

#ifdef __cplusplus
}
#endif

#endif /* PROTOCOL_COMPARE_H */
