cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

# Add compile flags for your own code here, such as add_compile_options(-Wall -Wextra).

# Include all the libraries here:
include(cmake/{{name}}.cmake)

if(RZ_BUILD STREQUAL "test")
    find_package(GTest REQUIRED)
    # The library's tests, built with the host's compiler. They don't ship.
    #
    #   SOURCES       The tests' sources: files, and folders of them.
    #   LIBRARIES     The library they test, and the test framework.
    #   CXX_STANDARD  Optional: the C++ standard they compile with, 26 if left out.
    v5_test({{name}}-test SOURCES test/{{name}} LIBRARIES {{name}} GTest::gtest_main)
elseif(RZ_BUILD)
    message(FATAL_ERROR "Unrecognized RZ_BUILD \"${RZ_BUILD}\": use test, or leave it unset to package the library.")
endif()
