cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

find_package(v5-cmake REQUIRED)

option(BUILD_TESTING "Build host tests" OFF)
include(CTest)

if(BUILD_TESTING)
    # Run these tests on your computer with pixi run test.
    find_package(GTest REQUIRED)

    #   SOURCES       Test files and any portable source files they exercise.
    #   HEADERS       Optional files or directories to expose instead of all of include/.
    #   LIBRARIES     Optional targets to link, including the test framework.
    #   CXX_STANDARD  Optional minimum C++ standard (default 26).
    v5_test({{name}}-test SOURCES test LIBRARIES GTest::gtest_main)
endif()

if(V5_TOOLCHAIN)
    # Build with pixi v5 build {{name}}. Find additional packages here before linking their targets.
    find_package(v5-platform REQUIRED)

    #   SOURCES       Source files or directories.
    #   HEADERS       Optional files or directories to expose instead of all of include/.
    #   PLATFORM      The platform target selected by the Pixi environment.
    #   LIBRARIES     Optional targets to link.
    #   ASSETS        Optional files or directories to embed. Read with v5::asset<"file">().
    #   CXX_STANDARD  Optional minimum C++ standard (default 26).
    v5_program({{name}} SOURCES src PLATFORM v5::platform)

    # Optional settings for this program.
    # v5_compile_options({{name}} -Wall -Wextra)
    # v5_compile_definitions({{name}} ENABLE_LOGGING=1)
    # v5_precompile_headers({{name}} <vector> <string>)
endif()
