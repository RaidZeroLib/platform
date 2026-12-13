cmake_minimum_required(VERSION 4.0)
project(bearing C CXX)

# Extra compile flags for your build.
add_compile_options(-Wall -Wextra -Werror)
include(cmake/bearing.cmake)

find_package(rz-pros REQUIRED)
v5_program(example SOURCES src/main.cpp ASSETS static PLATFORM pros::kernel LIBRARIES bearing)
