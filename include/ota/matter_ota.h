/**
 * @file    matter_ota.h
 * @brief   Secure OTA firmware update with integrity verification
 * @req     MAT-REQ-030, MAT-REQ-031
 * @version 1.0.0

 * @copyright Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
 */

#ifndef MATTER_OTA_H
#define MATTER_OTA_H

#include <stdint.h>
#include <stddef.h>
#include "mtt_common.h"

#ifdef __cplusplus
extern "C" {
#endif

#define MATTER_OTA_IMAGE_MAX_SIZE   (512U * 1024U)
#define MATTER_OTA_HASH_SHA256_LEN  32U

typedef enum {
    MATTER_OTA_STATE_IDLE = 0,
    MATTER_OTA_STATE_DOWNLOADING,
    MATTER_OTA_STATE_VERIFYING,
    MATTER_OTA_STATE_APPLYING,
    MATTER_OTA_STATE_COMPLETE,
    MATTER_OTA_STATE_ERROR
} matter_ota_state_t;

typedef struct {
    uint32_t version;
    uint8_t  sha256[MATTER_OTA_HASH_SHA256_LEN];
    size_t   image_size;
    const char *image_url;   /**< Cloud OTA artifact URL */
} matter_ota_image_info_t;

typedef void (*matter_ota_progress_cb_t)(matter_ota_state_t state, uint8_t percent, void *ctx);

mtt_status_t matter_ota_init(void);
mtt_status_t matter_ota_start(const matter_ota_image_info_t *info, matter_ota_progress_cb_t cb, void *ctx);
mtt_status_t matter_ota_verify_integrity(const uint8_t *image, size_t len,
                                         const uint8_t *expected_sha256);
mtt_status_t matter_ota_apply(void);
matter_ota_state_t matter_ota_get_state(void);

#ifdef __cplusplus
}
#endif

#endif /* MATTER_OTA_H */
