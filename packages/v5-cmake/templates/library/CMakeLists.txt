cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

# Extra compile flags for your build.
add_compile_options(-Wall -Wextra -Werror)
include(cmake/{{name}}.cmake)

if(RZ_BUILD STREQUAL "test")
    find_package(GTest REQUIRED)
    v5_test({{name}}-test SOURCES test/{{name}} LIBRARIES {{name}} GTest::gtest_main)
elseif(RZ_BUILD)
    message(FATAL_ERROR "Unrecognized RZ_BUILD \"${RZ_BUILD}\": use test, or leave it unset to package the library.")
endif()
