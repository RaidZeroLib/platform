cmake_minimum_required(VERSION 4.0)
project(toolchain CXX)

if(NOT V5_TOOLCHAIN STREQUAL "v5-gcc")
    message(FATAL_ERROR "Expected V5_TOOLCHAIN to be v5-gcc, got '${V5_TOOLCHAIN}'")
endif()

add_executable(main main.cpp)
target_compile_features(main PRIVATE cxx_std_26)
target_link_options(main PRIVATE --specs=nosys.specs)
