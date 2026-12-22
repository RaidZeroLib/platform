cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

include(cmake/{{name}}.cmake)

# Optional development settings. These do not ship with the library.
# v5_compile_options({{name}} -Wall -Wextra)
# v5_compile_definitions({{name}} ENABLE_LOGGING=1)
# v5_precompile_headers({{name}} <vector> <string>)

option(BUILD_TESTING "Build host tests" OFF)
include(CTest)

if(BUILD_TESTING)
    # Run these tests on your computer with pixi run test.
    find_package(GTest REQUIRED)

    #   SOURCES       Test files and any portable source files they exercise.
    #   HEADERS       Optional files or directories to expose instead of all of include/.
    #   LIBRARIES     Optional targets to link, including the test framework.
    #   CXX_STANDARD  Optional minimum C++ standard (default 26).
    v5_test({{name}}-test SOURCES test/{{name}} LIBRARIES {{name}} GTest::gtest_main)
endif()
