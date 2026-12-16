cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

# Add compile flags for your own code here, such as add_compile_options(-Wall -Wextra).

# The library, as it ships
include(cmake/{{name}}.cmake)

option(BUILD_TESTING "Build host tests" OFF)
include(CTest)
if(BUILD_TESTING)
    # pixi run test: the library's tests, on this computer. They don't ship.
    #
    #   SOURCES       The tests' sources: files, and folders of them.
    #   LIBRARIES     The library they test, and the test framework.
    #   CXX_STANDARD  Optional: the C++ standard they compile with, 26 if left out.
    find_package(GTest REQUIRED)
    v5_test({{name}}-test SOURCES tests LIBRARIES {{name}} GTest::gtest_main)
endif()
# Otherwise only the library is configured, which is how its recipe packages it
