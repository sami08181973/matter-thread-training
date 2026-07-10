# =============================================================================
# Copyright (c) 2026 Embedded AI Design labs Pvt Ltd. All rights reserved.
# Author: Muhammad Samiullah (CTO), Embedded AI Design labs Pvt Ltd
# =============================================================================

cmake_minimum_required(VERSION 3.20)
project(mtt_kafka_cpp VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(PkgConfig REQUIRED)
pkg_check_modules(RDKAFKA REQUIRED rdkafka)
pkg_check_modules(RDKAFKACPP REQUIRED rdkafka++)

add_executable(mtt_kafka_producer producer.cpp)
target_include_directories(mtt_kafka_producer PRIVATE ${RDKAFKA_INCLUDE_DIRS} ${RDKAFKACPP_INCLUDE_DIRS})
target_link_libraries(mtt_kafka_producer PRIVATE ${RDKAFKACPP_LIBRARIES} ${RDKAFKA_LIBRARIES})
target_compile_options(mtt_kafka_producer PRIVATE ${RDKAFKA_CFLAGS_OTHER} ${RDKAFKACPP_CFLAGS_OTHER})

add_executable(mtt_kafka_consumer consumer.cpp)
target_include_directories(mtt_kafka_consumer PRIVATE ${RDKAFKA_INCLUDE_DIRS} ${RDKAFKACPP_INCLUDE_DIRS})
target_link_libraries(mtt_kafka_consumer PRIVATE ${RDKAFKACPP_LIBRARIES} ${RDKAFKA_LIBRARIES})
target_compile_options(mtt_kafka_consumer PRIVATE ${RDKAFKA_CFLAGS_OTHER} ${RDKAFKACPP_CFLAGS_OTHER})
