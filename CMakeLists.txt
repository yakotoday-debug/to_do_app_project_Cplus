cmake_minimum_required(VERSION 3.20)
project(TaskPlanner)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

enable_testing()

add_library(task_lib
        src/Task.cpp
        src/Storage.cpp
        src/TaskManager.cpp
)

target_include_directories(task_lib PUBLIC src)

add_executable(task_planner src/main.cpp)
target_link_libraries(task_planner PRIVATE task_lib)

include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
FetchContent_MakeAvailable(googletest)

add_executable(task_tests tests/test_task_manager.cpp)
target_link_libraries(task_tests PRIVATE task_lib GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(task_tests)