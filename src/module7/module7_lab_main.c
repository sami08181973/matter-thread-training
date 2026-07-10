/**
 * @file    module7_lab_main.c
 * @brief   Module 7 hands-on lab — Security, OTA & Debugging
 * @details Secure commissioning, encrypted communication, OTA workflow,
 *          diagnostics, failure diagnosis, Wireshark/OpenThread sniffer.
 *
 * @req     MAT-REQ-027..034, MAT-REQ-010, MAT-REQ-011
 * @module  Module 7
 * @version 1.0.0
 *
 * @copyright Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
 * @author    Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
 */

#include "mtt_copyright.h"
#include "module7/matter_security_walkthrough.h"
#include "module7/matter_secure_commissioning_lab.h"
#include "module7/matter_secure_communication_lab.h"
#include "module7/matter_ota_workflow.h"
#include "module7/matter_debugging_lab.h"
#include "module7/matter_comm_failure_diagnosis.h"
#include "module7/matter_sniffer_lab.h"

#include "diagnostics/matter_diagnostics.h"

#include <stdio.h>

#ifdef MTT_ENABLE_CLOUD_HTTP
#include "virtual_hw/vhw_gpio.h"
#include "mtt_cloud_config.h"
#endif

static mtt_status_t module7_connect_cloud_vhw(void)
{
#ifdef MTT_ENABLE_CLOUD_HTTP
    mtt_cloud_config_t cfg;
    mtt_cloud_config_load(&cfg);

    printf("\n[Cloud VHW] Connecting %s to %s:%u ...\n",
           cfg.vhw.device_id, cfg.vhw.host, (unsigned)cfg.vhw.port);

    mtt_status_t st = vhw_gpio_init(&cfg.vhw);
    if (st == MTT_OK) {
        printf("[Cloud VHW] Secure deployment target ready.\n");
    }
    return st;
#else
    printf("\n[Note] Build with -DMTT_ENABLE_CLOUD_HTTP=ON for cloud virtual hardware.\n");
    return MTT_OK;
#endif
}

int main(void)
{
    matter_secure_commission_result_t comm_result;

    printf("=============================================================\n");
    printf(" Module 7: Security, OTA & Debugging\n");
    printf(" PASE/CASE · Certificates · OTA · Wireshark · Diagnostics\n");
    printf(" %s\n", MTT_COPYRIGHT_STRING);
    printf(" %s\n", MTT_AUTHOR_STRING);
    printf("=============================================================\n");

    matter_diag_init(MTT_LOG_INFO, NULL);

    matter_security_print_model();
    matter_security_print_certificates();
    matter_security_print_authentication();
    matter_security_print_encryption();
    matter_debugging_print_techniques();
    matter_sniffer_print_wireshark_filters();
    matter_sniffer_print_openthread_sniffer();
    matter_sniffer_print_cloud_capture_guide();

    if (matter_secure_commissioning_lab_run(&comm_result) != MTT_OK) {
        fprintf(stderr, "[ERR] Secure commissioning lab failed.\n");
        return 1;
    }

    if (matter_secure_communication_lab_run(&comm_result.case_session) != MTT_OK) {
        fprintf(stderr, "[ERR] Secure communication lab failed.\n");
        return 1;
    }

#ifdef MTT_ENABLE_CLOUD_HTTP
    {
        mtt_cloud_config_t cfg;
        mtt_cloud_config_load(&cfg);
        if (matter_ota_workflow_run(cfg.ota_url) != MTT_OK) {
            fprintf(stderr, "[ERR] OTA workflow failed.\n");
            return 1;
        }
    }
#else
    if (matter_ota_workflow_run("http://localhost:8080/ota/firmware.bin") != MTT_OK) {
        fprintf(stderr, "[ERR] OTA workflow failed.\n");
        return 1;
    }
#endif

    if (matter_debugging_lab_run() != MTT_OK) {
        fprintf(stderr, "[ERR] Debugging lab failed.\n");
        return 1;
    }

    if (matter_comm_failure_lab_run() != MTT_OK) {
        fprintf(stderr, "[ERR] Failure diagnosis lab failed.\n");
        return 1;
    }

    if (module7_connect_cloud_vhw() != MTT_OK) {
        fprintf(stderr, "[WARN] Cloud virtual hardware not connected.\n");
    }

    matter_security_deinit();

    printf("\n[OK] Module 7 lab complete.\n");
    printf("     HTML GUI: docs/modules/module7/index.html\n");
    printf("     Wireshark: python tools/module1_wireshark_demo.py --demo\n");
    printf("     Cloud VHW: http://localhost:8080/health\n");
    return 0;
}
