cmake_minimum_required(VERSION 4.0)
project(robot C CXX)
option(BUILD_TESTING "Build tests" OFF)
include(CTest)
find_package(v5-cmake REQUIRED)
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../platform")
find_package(test-platform REQUIRED)
# A caller variable must not add an implementation to a header-only package.
set(sources src/main.cpp)
include(cmake/punctuation.cmake)
unset(sources)
include(greeter.cmake)
include(cmake/sign.cmake)
# The author's own checks, which teams' builds don't get
target_compile_options(greeter PRIVATE -Wall -Werror)
# The program declares C++20, and CMake promotes it to C++23 through sign's wrapper.
add_library(robot_stamp INTERFACE)
target_link_libraries(robot_stamp INTERFACE sign)
add_library(robot_platform ALIAS test::platform)
v5_program(robot SOURCES src/main.cpp src/robot HEADERS include/greeter/robot ASSETS static/greeting.txt
    CXX_STANDARD 20 PLATFORM robot_platform LIBRARIES greeter robot_stamp)
if(ADD_HOST_TEST)
    v5_test(host-only SOURCES src/main.cpp)
endif()
