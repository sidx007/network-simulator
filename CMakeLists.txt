cmake_minimum_required(VERSION 3.14)
project(routing_sim CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Prevent MSVC runtime library mismatch
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

# Add headers directory
include_directories(src)

add_executable(routing_sim 
    src/main.cpp
    src/node.cpp
    src/network_topology.cpp
    src/distance_vector.cpp
    src/link_state.cpp
)

enable_testing()

add_executable(routing_sim_tests
    tests/cpp_tests/test_node.cpp
    tests/cpp_tests/test_dv.cpp
    tests/cpp_tests/test_ls.cpp
    src/node.cpp
    src/network_topology.cpp
    src/distance_vector.cpp
    src/link_state.cpp
)

target_link_libraries(routing_sim_tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(routing_sim_tests)
