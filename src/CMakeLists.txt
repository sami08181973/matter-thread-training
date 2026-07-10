# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Source build configuration
# =============================================================================

set(MTT_INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)

set(MTT_LIB_SOURCES
    virtual_hw/vhw_gpio.c
    virtual_hw/vhw_sensor.c
    virtual_hw/vhw_actuator.c
    matter/matter_data_model.c
    matter/matter_interaction.c
    matter/matter_commissioning.c
    matter/matter_cluster_std.c
    matter/matter_cluster_custom.c
    thread/thread_network.c
    thread/thread_otbr.c
    security/matter_security.c
    ota/matter_ota.c
    diagnostics/matter_diagnostics.c
)

if(MTT_ENABLE_CLOUD_HTTP)
    list(APPEND MTT_LIB_SOURCES virtual_hw/vhw_cloud_client.c)
endif()

add_library(mtt_core STATIC ${MTT_LIB_SOURCES})
target_include_directories(mtt_core PUBLIC ${MTT_INCLUDE_DIR})

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_core PUBLIC MTT_ENABLE_CLOUD_HTTP=1)
    if(WIN32)
        target_link_libraries(mtt_core PUBLIC ws2_32)
    endif()
endif()

if(MTT_ENABLE_VIRTUAL_HW)
    target_compile_definitions(mtt_core PUBLIC MTT_VIRTUAL_HW=1)
endif()

if(MTT_ENABLE_DIAGNOSTICS)
    target_compile_definitions(mtt_core PUBLIC MTT_DIAGNOSTICS=1)
endif()

add_executable(mtt_reference_app
    main/mtt_reference_app.c
    main/mtt_cloud_config.c
)
target_link_libraries(mtt_reference_app PRIVATE mtt_core)

install(TARGETS mtt_reference_app RUNTIME DESTINATION bin)

add_subdirectory(module1)
add_subdirectory(module2)
add_subdirectory(module3)
add_subdirectory(module4)
add_subdirectory(module5)
add_subdirectory(module6)
add_subdirectory(module7)
add_subdirectory(module8)
