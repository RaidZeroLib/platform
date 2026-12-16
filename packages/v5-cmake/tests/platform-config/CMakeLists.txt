# Finds the platform through v5-platform, as a project does: V5_PLATFORM is its name, and v5::platform its target
cmake_minimum_required(VERSION 4.0)
project(platform-config NONE)

find_package(v5-platform REQUIRED)
if(NOT V5_PLATFORM STREQUAL "stand-in")
    message(FATAL_ERROR "V5_PLATFORM is \"${V5_PLATFORM}\", not stand-in")
endif()
get_target_property(aliased v5::platform ALIASED_TARGET)
if(NOT aliased STREQUAL "stand-in::kernel")
    message(FATAL_ERROR "v5::platform is ${aliased}, not stand-in::kernel")
endif()
# Finding it again, as a library's file does after the project's, works
find_package(v5-platform REQUIRED)
