# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE1_SOURCES
    iot_ecosystem.c
    protocol_compare.c
    matter_sdk_layers.c
    wireshark_demo.c
)

add_library(mtt_module1 STATIC ${MTT_MODULE1_SOURCES})
target_include_directories(mtt_module1 PUBLIC ${MTT_INCLUDE_DIR})

add_executable(mtt_module1_lab module1_lab_main.c)
target_link_libraries(mtt_module1_lab PRIVATE mtt_module1)

install(TARGETS mtt_module1_lab RUNTIME DESTINATION bin)
