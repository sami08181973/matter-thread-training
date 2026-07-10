/**
 * @file    mtt_cloud_config.c
 * @brief   Load AWS/GCP/local cloud configuration from environment
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#include "mtt_cloud_config.h"
#include "virtual_hw/vhw_cloud_client.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief   Resolve cloud provider enum from MTT_CLOUD_PROVIDER env var
 *
 * @return  Provider identifier
 */
static mtt_cloud_provider_t mtt_cloud_parse_provider(void)
{
    const char *p = getenv("MTT_CLOUD_PROVIDER");
    if (p == NULL) {
        return MTT_CLOUD_LOCAL;
    }
    if (strcmp(p, "aws") == 0 || strcmp(p, "AWS") == 0) {
        return MTT_CLOUD_AWS;
    }
    if (strcmp(p, "gcp") == 0 || strcmp(p, "GCP") == 0) {
        return MTT_CLOUD_GCP;
    }
    return MTT_CLOUD_LOCAL;
}

/**
 * @brief   Get human-readable cloud provider name
 *
 * @param[in] provider  Provider enum
 *
 * @return  Static string name
 */
const char *mtt_cloud_provider_name(mtt_cloud_provider_t provider)
{
    switch (provider) {
    case MTT_CLOUD_AWS:   return "AWS";
    case MTT_CLOUD_GCP:   return "GCP";
    default:              return "Local/Docker";
    }
}

static char s_cloud_host[VHW_CLOUD_HOST_MAX];
static char s_cloud_device[VHW_CLOUD_DEVICE_MAX];

/**
 * @brief   Load full cloud configuration from environment variables
 *
 * @details Reads MTT_CLOUD_HOST, MTT_CLOUD_PORT, MTT_DEVICE_ID,
 *          MTT_CONTROLLER_ADDR, MTT_OTA_URL, MTT_CLOUD_PROVIDER.
 *
 * @param[out] out  Populated configuration structure
 */
void mtt_cloud_config_load(mtt_cloud_config_t *out)
{
    if (out == NULL) {
        return;
    }

    memset(out, 0, sizeof(*out));
    out->provider = mtt_cloud_parse_provider();

    vhw_cloud_client_cfg_t client_cfg;
    vhw_cloud_client_load_env(&client_cfg);

    (void)strncpy(s_cloud_host, client_cfg.host, sizeof(s_cloud_host) - 1U);
    (void)strncpy(s_cloud_device, client_cfg.device_id, sizeof(s_cloud_device) - 1U);

    out->vhw.host       = s_cloud_host;
    out->vhw.port       = client_cfg.port;
    out->vhw.device_id  = s_cloud_device;
    out->vhw.timeout_ms = client_cfg.timeout_ms;

    const char *ctrl = getenv("MTT_CONTROLLER_ADDR");
    const char *ota  = getenv("MTT_OTA_URL");

    out->controller_addr = (ctrl != NULL) ? ctrl : "chip-tool.cloud-lab.local";
    out->ota_url         = (ota != NULL) ? ota : "https://ota.cloud-lab.matter-training/firmware-v2.bin";

    printf("[MTT-CLOUD] Provider=%s Host=%s:%u Device=%s\n",
           mtt_cloud_provider_name(out->provider),
           out->vhw.host, out->vhw.port, out->vhw.device_id);
}
