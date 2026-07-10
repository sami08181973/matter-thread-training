# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE8_SOURCES
    capstone_types.c
    capstone_env_sensor.c
    capstone_smart_home.c
    capstone_controller.c
    capstone_e2e_validation.c
    capstone_walkthrough.c
)

add_library(mtt_module8 STATIC ${MTT_MODULE8_SOURCES})
target_include_directories(mtt_module8 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module8 PUBLIC
    mtt_core
    mtt_module2
    mtt_module3
    mtt_module6
)

add_executable(mtt_module8_lab module8_lab_main.c)
target_sources(mtt_module8_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module8_lab PRIVATE
    mtt_module8
    mtt_module7
    mtt_module6
    mtt_module3
    mtt_module2
    mtt_core
)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module8_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module8_lab RUNTIME DESTINATION bin)
