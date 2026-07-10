/**
 * @file    mtt_cloud_config.h
 * @brief   Cloud provider configuration (AWS, GCP, local Docker)
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MTT_CLOUD_CONFIG_H
#define MTT_CLOUD_CONFIG_H

#include "virtual_hw/vhw_types.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    MTT_CLOUD_LOCAL = 0,
    MTT_CLOUD_AWS,
    MTT_CLOUD_GCP
} mtt_cloud_provider_t;

typedef struct {
    mtt_cloud_provider_t provider;
    vhw_cloud_config_t   vhw;
    const char          *controller_addr;
    const char          *ota_url;
} mtt_cloud_config_t;

void mtt_cloud_config_load(mtt_cloud_config_t *out);
const char *mtt_cloud_provider_name(mtt_cloud_provider_t provider);

#ifdef __cplusplus
}
#endif

#endif /* MTT_CLOUD_CONFIG_H */
