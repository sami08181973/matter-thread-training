# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE6_SOURCES
    thread_formation_walkthrough.c
    thread_network_formation.c
    thread_ipv6_addressing.c
    thread_communication_lab.c
    thread_otbr_operations.c
    thread_mesh_troubleshoot.c
    matter_thread_network.c
    thread_openthread_cli.c
)

add_library(mtt_module6 STATIC ${MTT_MODULE6_SOURCES})
target_include_directories(mtt_module6 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module6 PUBLIC mtt_core mtt_module5)

add_executable(mtt_module6_lab module6_lab_main.c)
target_sources(mtt_module6_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module6_lab PRIVATE mtt_module6 mtt_module5 mtt_core)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module6_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module6_lab RUNTIME DESTINATION bin)
