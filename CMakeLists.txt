# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

# =============================================================================
# Matter-over-Thread Cloud Virtual Hardware Training Reference Application
# =============================================================================
# Build system: CMake + Ninja (TOOL-009, TOOL-010)
# Target:      Cloud-hosted virtual hardware lab (Docker / QEMU / remote simulator)
# Requirements: MAT-REQ-012, MAT-REQ-013, MAT-REQ-037
# =============================================================================

cmake_minimum_required(VERSION 3.20)
project(matter_thread_training
    VERSION 1.0.0
    DESCRIPTION "Matter-over-Thread reference application with cloud virtual hardware"
    LANGUAGES C CXX
)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(MTT_ENABLE_CLOUD_HTTP  "Enable HTTP client for AWS/GCP cloud simulator" ON)
option(MTT_ENABLE_VIRTUAL_HW   "Enable cloud virtual hardware backend" ON)
option(MTT_ENABLE_TESTS        "Build unit tests" ON)
option(MTT_ENABLE_DIAGNOSTICS  "Enable Matter diagnostics and logging" ON)

add_subdirectory(src)

if(MTT_ENABLE_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
