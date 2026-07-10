# =============================================================================
# Copyright (c) 2026 Embedded AI Design Labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design Labs Pvt Ltd
# =============================================================================

set(MTT_MODULE5_SOURCES
    thread_fundamentals_types.c
    thread_architecture_walkthrough.c
    thread_topology_lab.c
    thread_routing_lab.c
    smart_building_mesh.c
    thread_packet_analyzer.c
)

add_library(mtt_module5 STATIC ${MTT_MODULE5_SOURCES})
target_include_directories(mtt_module5 PUBLIC ${MTT_INCLUDE_DIR})
target_link_libraries(mtt_module5 PUBLIC mtt_core)

add_executable(mtt_module5_lab module5_lab_main.c)
target_sources(mtt_module5_lab PRIVATE ${CMAKE_SOURCE_DIR}/src/main/mtt_cloud_config.c)
target_link_libraries(mtt_module5_lab PRIVATE mtt_module5 mtt_core)

if(MTT_ENABLE_CLOUD_HTTP)
    target_compile_definitions(mtt_module5_lab PRIVATE MTT_ENABLE_CLOUD_HTTP=1)
endif()

install(TARGETS mtt_module5_lab RUNTIME DESTINATION bin)
