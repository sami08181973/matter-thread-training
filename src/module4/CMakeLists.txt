# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE4_SOURCES
    matter_embedded_types.c
    matter_firmware_walkthrough.c
    matter_platform_map.c
    matter_build_config.c
    matter_extended_app.c
    matter_custom_capability.c
)

add_library(mtt_module4 STATIC ${MTT_MODULE4_SOURCES})
target_include_directories(mtt_module4 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module4 PUBLIC mtt_core mtt_module1)

add_executable(mtt_module4_lab module4_lab_main.c)
target_sources(mtt_module4_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module4_lab PRIVATE mtt_module4 mtt_module1 mtt_core)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module4_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module4_lab RUNTIME DESTINATION bin)
