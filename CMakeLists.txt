cmake_minimum_required(VERSION 3.14)
project(TravelPlanner VERSION 6.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directories
include_directories(include)

# Fetch GoogleTest
include(FetchContent)
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
# For Windows: Prevent overriding the parent project's compiler/linker settings
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

# Main Application
add_executable(TravelPlanner src/main.cpp)
target_include_directories(TravelPlanner PRIVATE include)

# Tests
enable_testing()

add_executable(run_tests tests/tests.cpp)
target_link_libraries(run_tests GTest::gtest_main)
target_include_directories(run_tests PRIVATE include)

include(GoogleTest)
gtest_discover_tests(run_tests)
