# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE2_SOURCES
    matter_architecture_walkthrough.c
    matter_transport_select.c
    smart_lighting_system.c
)

add_library(mtt_module2 STATIC ${MTT_MODULE2_SOURCES})
target_include_directories(mtt_module2 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module2 PUBLIC mtt_core)

add_executable(mtt_module2_lab module2_lab_main.c)
target_sources(mtt_module2_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module2_lab PRIVATE mtt_module2 mtt_core)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module2_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module2_lab RUNTIME DESTINATION bin)
