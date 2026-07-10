# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Unit tests with requirement traceability
# =============================================================================

add_executable(mtt_test_data_model
    test_data_model.c
)
target_link_libraries(mtt_test_data_model PRIVATE mtt_core)
target_include_directories(mtt_test_data_model PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_executable(mtt_test_commissioning
    test_commissioning.c
)
target_link_libraries(mtt_test_commissioning PRIVATE mtt_core)
target_include_directories(mtt_test_commissioning PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_executable(mtt_test_module2_smart_lighting
    test_module2_smart_lighting.c
)
target_link_libraries(mtt_test_module2_smart_lighting PRIVATE mtt_module2 mtt_core)
target_include_directories(mtt_test_module2_smart_lighting PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_executable(mtt_test_module3_commissioning
    test_module3_commissioning.c
)
target_link_libraries(mtt_test_module3_commissioning PRIVATE mtt_module3 mtt_core)
target_include_directories(mtt_test_module3_commissioning PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME test_data_model COMMAND mtt_test_data_model)
add_test(NAME test_commissioning COMMAND mtt_test_commissioning)
add_test(NAME test_module2_smart_lighting COMMAND mtt_test_module2_smart_lighting)
add_test(NAME test_module3_commissioning COMMAND mtt_test_module3_commissioning)

set_tests_properties(test_data_model PROPERTIES LABELS "MAT-REQ-005;MAT-REQ-006")
set_tests_properties(test_commissioning PROPERTIES LABELS "MAT-REQ-008;MAT-REQ-009")
set_tests_properties(test_module2_smart_lighting PROPERTIES LABELS "MAT-REQ-005;MAT-REQ-006;MAT-REQ-007;MAT-REQ-014")
set_tests_properties(test_module3_commissioning PROPERTIES LABELS "MAT-REQ-007;MAT-REQ-008;MAT-REQ-009;MAT-REQ-010;MAT-REQ-011")

add_executable(mtt_test_module4_custom_cluster
    test_module4_custom_cluster.c
)
target_link_libraries(mtt_test_module4_custom_cluster PRIVATE mtt_module4 mtt_module1 mtt_core)
target_include_directories(mtt_test_module4_custom_cluster PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME test_module4_custom_cluster COMMAND mtt_test_module4_custom_cluster)
set_tests_properties(test_module4_custom_cluster PROPERTIES LABELS "MAT-REQ-012;MAT-REQ-013;MAT-REQ-015")

add_executable(mtt_test_module5_thread_mesh
    test_module5_thread_mesh.c
)
target_link_libraries(mtt_test_module5_thread_mesh PRIVATE mtt_module5 mtt_core)
target_include_directories(mtt_test_module5_thread_mesh PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME test_module5_thread_mesh COMMAND mtt_test_module5_thread_mesh)
set_tests_properties(test_module5_thread_mesh PROPERTIES LABELS "MAT-REQ-019;MAT-REQ-022;MAT-REQ-023;MAT-REQ-024;MAT-REQ-026")

add_executable(mtt_test_module6_thread_network
    test_module6_thread_network.c
)
target_link_libraries(mtt_test_module6_thread_network PRIVATE mtt_module6 mtt_module5 mtt_core)
target_include_directories(mtt_test_module6_thread_network PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME test_module6_thread_network COMMAND mtt_test_module6_thread_network)
set_tests_properties(test_module6_thread_network PROPERTIES LABELS "MAT-REQ-021;MAT-REQ-023;MAT-REQ-024;MAT-REQ-025;MAT-REQ-026")

add_executable(mtt_test_module7_security_ota
    test_module7_security_ota.c
)
target_link_libraries(mtt_test_module7_security_ota PRIVATE mtt_module7 mtt_core)
target_include_directories(mtt_test_module7_security_ota PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME test_module7_security_ota COMMAND mtt_test_module7_security_ota)
set_tests_properties(test_module7_security_ota PROPERTIES LABELS "MAT-REQ-027;MAT-REQ-029;MAT-REQ-030;MAT-REQ-031;MAT-REQ-032;MAT-REQ-034")

add_executable(mtt_test_module8_capstone
    test_module8_capstone.c
)
target_link_libraries(mtt_test_module8_capstone PRIVATE
    mtt_module8 mtt_module7 mtt_module6 mtt_module3 mtt_module2 mtt_core
)
target_include_directories(mtt_test_module8_capstone PRIVATE ${CMAKE_SOURCE_DIR}/include)

add_test(NAME test_module8_capstone COMMAND mtt_test_module8_capstone)
set_tests_properties(test_module8_capstone PROPERTIES LABELS "MAT-REQ-035;MAT-REQ-036;MAT-REQ-037;MAT-REQ-038")
