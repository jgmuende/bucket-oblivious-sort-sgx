cmake_minimum_required(VERSION 3.16)
project(BOS VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable testing
enable_testing()

# Include directories
include_directories(include)

find_package(OpenSSL REQUIRED)
find_package(Threads REQUIRED)

# Library target
add_library(bos_core
    src/mergesplit.cpp
    src/orp.cpp
    src/bos.cpp
)
target_link_libraries(bos_core PUBLIC OpenSSL::Crypto Threads::Threads)

# Tests
add_executable(test_route_bit tests/test_route_bit.cpp)
target_link_libraries(test_route_bit bos_core)
add_test(NAME test_route_bit COMMAND test_route_bit)

add_executable(test_bitonic tests/test_bitonic.cpp)
target_link_libraries(test_bitonic bos_core)
add_test(NAME test_bitonic COMMAND test_bitonic)

add_executable(test_mergesplit tests/test_mergesplit.cpp)
target_link_libraries(test_mergesplit bos_core)
add_test(NAME test_mergesplit COMMAND test_mergesplit)

add_executable(test_orp tests/test_orp.cpp)
target_link_libraries(test_orp bos_core)
add_test(NAME test_orp COMMAND test_orp)

add_executable(test_bos tests/test_bos.cpp)
target_link_libraries(test_bos bos_core)
add_test(NAME test_bos COMMAND test_bos)

# Benchmark
add_executable(bos_bench bench/bos_bench.cpp)
target_link_libraries(bos_bench bos_core)
