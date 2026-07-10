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

add_test(NAME test_data_model COMMAND mtt_test_data_model)
add_test(NAME test_commissioning COMMAND mtt_test_commissioning)

set_tests_properties(test_data_model PROPERTIES LABELS "MAT-REQ-005;MAT-REQ-006")
set_tests_properties(test_commissioning PROPERTIES LABELS "MAT-REQ-008;MAT-REQ-009")
