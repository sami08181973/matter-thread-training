/**
 * @file    mtt_reference_app.c
 * @brief   Matter-over-Thread reference application for cloud virtual hardware lab
 * @details End-to-end training application integrating:
 *            - Virtual GPIO, sensors, actuators (cloud simulator)
 *            - Matter data model, clusters, commissioning, interaction model
 *            - Thread mesh networking and OTBR
 *            - PASE/CASE security, OTA updates, diagnostics
 *
 * @req     MAT-REQ-037, MAT-REQ-035, MAT-REQ-036, MAT-REQ-038
 * @tool    TOOL-001..TOOL-020
 * @version 1.0.0
 *
 * @pre     Embedded Systems / IoT / Firmware development experience
 * @pre     Strong C/C++ proficiency
 * @pre     TCP/IP, IPv6, networking fundamentals
 * @pre     RTOS concepts (FreeRTOS) desirable
 * @pre     BLE and Wi-Fi basics
 * @pre     VS Code, ESP-IDF, or Nordic SDK experience advantageous

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "mtt_common.h"
#include "mtt_copyright.h"
#include "virtual_hw/vhw_gpio.h"
#include "virtual_hw/vhw_sensor.h"
#include "virtual_hw/vhw_actuator.h"
#include "matter/matter_data_model.h"
#include "matter/matter_interaction.h"
#include "matter/matter_commissioning.h"
#include "matter/matter_cluster_std.h"
#include "matter/matter_cluster_custom.h"
#include "thread/thread_network.h"
#include "thread/thread_otbr.h"
#include "security/matter_security.h"
#include "ota/matter_ota.h"
#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>
#include <string.h>

#include "mtt_cloud_config.h"

/* -------------------------------------------------------------------------- */
/* Application configuration                                                  */
/* -------------------------------------------------------------------------- */

#define MTT_VENDOR_ID    0xFFF1U
#define MTT_PRODUCT_ID   0x8001U
#define MTT_NODE_ID      0x0000000AABBCCDDULL

static matter_node_t           s_node;
static matter_endpoint_t       s_endpoint;
static matter_cluster_t        s_clusters[4];
static matter_commission_payload_t s_comm_payload;
static mtt_cloud_config_t          s_cloud_app;

/**
 * @brief   OTA progress callback — reports download/verify/apply state
 *
 * @param[in] state    Current OTA state
 * @param[in] percent  Completion percentage (0–100)
 * @param[in] ctx      User context (unused)
 */
static void app_ota_progress_cb(matter_ota_state_t state, uint8_t percent, void *ctx)
{
    (void)ctx;
    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-030", "OTA progress: state=%d percent=%u%%",
            (int)state, percent);
}

/**
 * @brief   Build Matter endpoint with standard and custom clusters
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-005, MAT-REQ-014, MAT-REQ-015
 */
static mtt_status_t app_build_data_model(void)
{
    mtt_status_t status;

    status = matter_node_init(&s_node, MTT_NODE_ID);
    if (status != MTT_OK) {
        return status;
    }

    status = matter_cluster_on_off_create(&s_clusters[0]);
    if (status != MTT_OK) return status;

    status = matter_cluster_level_control_create(&s_clusters[1]);
    if (status != MTT_OK) return status;

    status = matter_cluster_temp_measurement_create(&s_clusters[2]);
    if (status != MTT_OK) return status;

    status = matter_cluster_custom_create(&s_clusters[3]);
    if (status != MTT_OK) return status;

    s_endpoint.id            = 1U;
    s_endpoint.device_type   = 0x0100U;  /* On/Off Light */
    s_endpoint.clusters      = s_clusters;
    s_endpoint.cluster_count = 4U;

    return matter_node_add_endpoint(&s_node, &s_endpoint);
}

/**
 * @brief   Initialize cloud virtual hardware peripherals
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-016, MAT-REQ-017, MAT-REQ-018
 */
static mtt_status_t app_init_virtual_hardware(void)
{
    mtt_cloud_config_load(&s_cloud_app);

    vhw_cloud_config_t cloud = {
        .host       = s_cloud_app.vhw.host,
        .port       = s_cloud_app.vhw.port,
        .device_id  = s_cloud_app.vhw.device_id,
        .timeout_ms = s_cloud_app.vhw.timeout_ms
    };

    mtt_status_t status = vhw_gpio_init(&cloud);
    if (status != MTT_OK) return status;

    vhw_gpio_config_t gpio_cfg = {
        .pin           = 2U,
        .direction     = VHW_GPIO_DIR_OUTPUT,
        .pull          = VHW_GPIO_PULL_NONE,
        .initial_level = false
    };
    status = vhw_gpio_configure(&gpio_cfg);
    if (status != MTT_OK) return status;

    status = vhw_sensor_init(&cloud);
    if (status != MTT_OK) return status;

    return vhw_actuator_init(&cloud);
}

/**
 * @brief   Configure and start Thread mesh network with OTBR
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-019..025
 */
static mtt_status_t app_init_thread_stack(void)
{
    thread_network_config_t net_cfg;
    memset(&net_cfg, 0, sizeof(net_cfg));
    (void)strncpy(net_cfg.network_name, "MatterTrain", THREAD_NETWORK_NAME_LEN);
    net_cfg.pan_id  = 0x1234U;
    net_cfg.channel = 15U;
    memset(net_cfg.network_key, 0xAB, THREAD_NETWORK_KEY_LEN);

    mtt_status_t status = thread_network_init(&net_cfg);
    if (status != MTT_OK) return status;

    status = thread_network_start();
    if (status != MTT_OK) return status;

    thread_otbr_config_t otbr_cfg = {
        .backbone_if    = "eth0",
        .thread_if      = "wpan0",
        .nat64_enabled  = true,
        .dns_sd_enabled = true
    };

    status = thread_otbr_init(&otbr_cfg);
    if (status != MTT_OK) return status;

    return thread_otbr_start();
}

/**
 * @brief   Run Matter commissioning flow (QR + PASE) and establish CASE
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-008, MAT-REQ-009, MAT-REQ-010, MAT-REQ-011
 */
static mtt_status_t app_run_commissioning(void)
{
    mtt_status_t status = matter_commission_generate_payload(
        &s_comm_payload, MTT_VENDOR_ID, MTT_PRODUCT_ID);
    if (status != MTT_OK) return status;

    matter_commission_config_t comm_cfg = {
        .method          = MATTER_COMMISSION_QR_CODE,
        .controller_addr = s_cloud_app.controller_addr,
        .timeout_ms      = 60000U
    };

    status = matter_commission_start(&comm_cfg, &s_comm_payload);
    if (status != MTT_OK) {
        matter_diag_troubleshoot_commission();
        return status;
    }

    matter_cert_bundle_t peer = {
        .device_cert_pem = "-----BEGIN CERTIFICATE-----\nTRAINING\n-----END CERTIFICATE-----",
        .device_key_pem  = "-----BEGIN EC PRIVATE KEY-----\nTRAINING\n-----END EC PRIVATE KEY-----",
        .ca_cert_pem     = "-----BEGIN CERTIFICATE-----\nCA\n-----END CERTIFICATE-----"
    };

    matter_secure_session_t case_session;
    status = matter_security_case_establish(&case_session, &peer);
    if (status != MTT_OK) return status;

    return matter_commission_complete();
}

/**
 * @brief   Demonstrate end-to-end controller-to-device interaction
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-036, MAT-REQ-038
 */
static mtt_status_t app_validate_e2e_communication(void)
{
    /* Invoke On command via Interaction Model */
    mtt_status_t status = matter_interaction_invoke_command(
        &s_node, 1U, MATTER_CLUSTER_ID_ON_OFF, MATTER_CMD_ON_OFF_ON, NULL, 0U);
    if (status != MTT_OK) return status;

    matter_cluster_t *on_off = NULL;
    status = matter_node_find_cluster(&s_node, 1U, MATTER_CLUSTER_ID_ON_OFF, &on_off);
    if (status == MTT_OK) {
        matter_cluster_on_off_handle_command(on_off, MATTER_CMD_ON_OFF_ON);
    }

    /* Read temperature sensor and update cluster attribute */
    vhw_sensor_reading_t reading;
    status = vhw_sensor_read(VHW_SENSOR_TEMPERATURE, &reading);
    if (status == MTT_OK) {
        int16_t temp_centi = (int16_t)(reading.value * 100.0f);
        matter_cluster_t *temp = NULL;
        if (matter_node_find_cluster(&s_node, 1U, MATTER_CLUSTER_ID_TEMP_MEASUREMENT, &temp) == MTT_OK) {
            matter_cluster_temp_measurement_update(temp, temp_centi);
        }
    }

    matter_cluster_t *custom = NULL;
    if (matter_node_find_cluster(&s_node, 1U, MATTER_CLUSTER_ID_CUSTOM_TRAINING, &custom) == MTT_OK) {
        matter_cluster_custom_increment(custom);
    }

    MTT_LOG(MTT_LOG_INFO, "MAT-REQ-036", "End-to-end validation complete");
    return MTT_OK;
}

/**
 * @brief   Execute secure OTA update workflow
 *
 * @return  MTT_OK on success
 *
 * @req     MAT-REQ-030, MAT-REQ-031
 */
static mtt_status_t app_run_ota_update(void)
{
    matter_ota_init();

    matter_ota_image_info_t info = {
        .version    = 2U,
        .image_size = 4096U,
        .image_url  = s_cloud_app.ota_url
    };

    mtt_status_t status = matter_ota_start(&info, app_ota_progress_cb, NULL);
    if (status != MTT_OK) return status;

    uint8_t dummy_image[] = "MATTER_OTA_TRAINING_IMAGE_V1";
    status = matter_ota_verify_integrity(dummy_image, sizeof(dummy_image) - 1U, NULL);
    if (status != MTT_OK) return status;

    return matter_ota_apply();
}

/**
 * @brief   Application entry point
 *
 * @details Initializes all subsystems and runs the Matter-over-Thread
 *          reference workflow on cloud virtual hardware.
 *
 * @return  0 on success, 1 on failure
 *
 * @req     MAT-REQ-037
 */
int main(void)
{
    printf("=============================================================\n");
    printf(" Matter-over-Thread Training Reference (Cloud Virtual HW)\n");
    printf(" Version %d.%d.%d\n", MTT_VERSION_MAJOR, MTT_VERSION_MINOR, MTT_VERSION_PATCH);
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_diag_init(MTT_LOG_INFO, "mtt_reference.log");

    matter_cert_bundle_t certs = {
        .device_cert_pem = "-----BEGIN CERTIFICATE-----\nDEVICE\n-----END CERTIFICATE-----",
        .device_key_pem  = "-----BEGIN EC PRIVATE KEY-----\nKEY\n-----END EC PRIVATE KEY-----",
        .ca_cert_pem     = "-----BEGIN CERTIFICATE-----\nCA\n-----END CERTIFICATE-----"
    };

    if (matter_security_init(&certs) != MTT_OK) return 1;
    if (app_init_virtual_hardware() != MTT_OK) return 1;
    if (app_build_data_model() != MTT_OK) return 1;
    if (app_init_thread_stack() != MTT_OK) return 1;
    if (app_run_commissioning() != MTT_OK) return 1;
    if (app_validate_e2e_communication() != MTT_OK) return 1;
    if (app_run_ota_update() != MTT_OK) return 1;

    matter_diag_dump_network_state();

    printf("\n[OK] Matter-over-Thread reference application completed successfully.\n");
    printf("     QR Payload : %s\n", s_comm_payload.qr_payload);
    printf("     Manual Code: %s\n", s_comm_payload.manual_code);

    vhw_gpio_deinit();
    vhw_sensor_deinit();
    vhw_actuator_deinit();
    matter_security_deinit();

    return 0;
}
