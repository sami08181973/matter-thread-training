# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE3_SOURCES
    matter_commissioning_types.c
    matter_commissioning_walkthrough.c
    matter_pairing_flow.c
    smart_plug_system.c
    matter_interaction_lab.c
)

add_library(mtt_module3 STATIC ${MTT_MODULE3_SOURCES})
target_include_directories(mtt_module3 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module3 PUBLIC mtt_core)

add_executable(mtt_module3_lab module3_lab_main.c)
target_sources(mtt_module3_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module3_lab PRIVATE mtt_module3 mtt_core)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module3_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module3_lab RUNTIME DESTINATION bin)
