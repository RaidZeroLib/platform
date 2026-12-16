cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

include(cmake/{{name}}.cmake)

# The example program uses this library on a robot. It does not ship with the library.
find_package(v5-platform REQUIRED)
v5_program(example SOURCES src/main.cpp PLATFORM v5::platform LIBRARIES {{name}})
