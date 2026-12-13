cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

# Extra compile flags for your build.
add_compile_options(-Wall -Wextra -Werror)
include(cmake/{{name}}.cmake)

v5_program(example SOURCES src/main.cpp PLATFORM pros::kernel LIBRARIES {{name}})
