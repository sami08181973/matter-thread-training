/**
 * @file    capstone_controller.c
 * @brief   Matter Controller implementation
 * @req     MAT-REQ-008, MAT-REQ-010, MAT-REQ-011, MAT-REQ-036
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "module8/capstone_controller.h"

#include "matter/matter_commissioning.h"
#include "security/matter_security.h"

#include <stdio.h>

static matter_cert_bundle_t s_capstone_certs = {
    .device_cert_pem = "-----BEGIN CERTIFICATE-----\nCAPSTONE-CTRL\n-----END CERTIFICATE-----",
    .device_key_pem  = "-----BEGIN EC PRIVATE KEY-----\nCAPSTONE-KEY\n-----END EC PRIVATE KEY-----",
    .ca_cert_pem     = "-----BEGIN CERTIFICATE-----\nCAPSTONE-CA\n-----END CERTIFICATE-----"
};

static mtt_status_t capstone_commission_device(const char *controller_addr,
                                               uint32_t vendor_id,
                                               uint16_t product_id,
                                               const char *device_label)
{
    matter_commission_payload_t payload;
    matter_commission_config_t cfg;
    matter_secure_session_t case_session;
    mtt_status_t st;

    st = matter_commission_generate_payload(&payload, vendor_id, product_id);
    if (st != MTT_OK) {
        return st;
    }

    cfg.method          = MATTER_COMMISSION_QR_CODE;
    cfg.controller_addr = controller_addr;
    cfg.timeout_ms      = 60000U;

    st = matter_commission_start(&cfg, &payload);
    if (st != MTT_OK) {
        return st;
    }

    st = matter_security_case_establish(&case_session, &s_capstone_certs);
    if (st != MTT_OK) {
        (void)matter_commission_abort();
        return st;
    }

    st = matter_commission_complete();
    if (st != MTT_OK) {
        return st;
    }

    printf("[OK] Controller commissioned %s (product=0x%04X)\n",
           device_label, (unsigned)product_id);
    return MTT_OK;
}

mtt_status_t capstone_controller_init(capstone_matter_controller_t *ctrl,
                                      const char *controller_addr)
{
    if (ctrl == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    ctrl->controller_addr     = (controller_addr != NULL) ? controller_addr : "localhost";
    ctrl->devices_commissioned = 0U;

    return matter_security_init(&s_capstone_certs);
}

mtt_status_t capstone_controller_commission_all(capstone_matter_controller_t *ctrl,
                                                capstone_smart_home_t *home)
{
    mtt_status_t st;

    if (ctrl == NULL || home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    printf("\n=== Matter Controller — Secure Commissioning (CHIP Tool sim) ===\n");
    printf("  Controller endpoint: %s\n", ctrl->controller_addr);

    st = capstone_commission_device(ctrl->controller_addr, CAPSTONE_VENDOR_ID,
                                    CAPSTONE_PRODUCT_ID_LIGHT, "Smart Light");
    if (st != MTT_OK) {
        return st;
    }
    home->commissioned_count++;
    ctrl->devices_commissioned++;

    st = capstone_commission_device(ctrl->controller_addr, CAPSTONE_VENDOR_ID,
                                    CAPSTONE_PRODUCT_ID_PLUG, "Smart Plug");
    if (st != MTT_OK) {
        return st;
    }
    home->plug.commissioned = true;
    home->commissioned_count++;
    ctrl->devices_commissioned++;

    st = capstone_commission_device(ctrl->controller_addr, CAPSTONE_VENDOR_ID,
                                    CAPSTONE_PRODUCT_ID_SENSOR, "Environmental Sensor");
    if (st != MTT_OK) {
        return st;
    }
    home->sensor.commissioned = true;
    home->commissioned_count++;
    ctrl->devices_commissioned++;

    printf("[OK] All %u devices commissioned to fabric\n", (unsigned)CAPSTONE_DEVICE_COUNT);
    return MTT_OK;
}

mtt_status_t capstone_controller_set_light(capstone_smart_home_t *home, bool on)
{
    if (home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }
    return smart_lighting_set_on_off(&home->light, on);
}

mtt_status_t capstone_controller_set_plug(capstone_smart_home_t *home, bool on)
{
    if (home == NULL) {
        return MTT_ERR_INVALID_ARG;
    }
    return smart_plug_set_on_off(&home->plug, on);
}

mtt_status_t capstone_controller_read_sensor(capstone_smart_home_t *home,
                                             int16_t *temp_centi)
{
    mtt_status_t st;

    if (home == NULL || temp_centi == NULL) {
        return MTT_ERR_INVALID_ARG;
    }

    (void)capstone_env_sensor_update_from_vhw(&home->sensor);
    st = capstone_env_sensor_read_temperature(&home->sensor, temp_centi);
    return st;
}
