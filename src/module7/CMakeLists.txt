# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE7_SOURCES
    matter_security_model_types.c
    matter_security_walkthrough.c
    matter_secure_commissioning_lab.c
    matter_secure_communication_lab.c
    matter_ota_workflow.c
    matter_debugging_lab.c
    matter_comm_failure_diagnosis.c
    matter_sniffer_lab.c
)

add_library(mtt_module7 STATIC ${MTT_MODULE7_SOURCES})
target_include_directories(mtt_module7 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module7 PUBLIC mtt_core)

add_executable(mtt_module7_lab module7_lab_main.c)
target_sources(mtt_module7_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module7_lab PRIVATE mtt_module7 mtt_core)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module7_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module7_lab RUNTIME DESTINATION bin)
