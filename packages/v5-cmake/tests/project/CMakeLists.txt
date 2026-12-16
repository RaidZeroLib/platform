cmake_minimum_required(VERSION 4.0)
project(robot C CXX)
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
# Lower than the default, and no lower than its libraries need
v5_program(robot SOURCES src/main.cpp src/robot ASSETS static/greeting.txt CXX_STANDARD 23 PLATFORM test::platform
    LIBRARIES greeter sign)
