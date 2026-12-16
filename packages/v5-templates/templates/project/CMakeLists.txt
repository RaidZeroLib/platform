cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

# Add compile flags for your own code here, such as add_compile_options(-Wall -Wextra).

find_package(v5-cmake REQUIRED)

option(BUILD_TESTING "Build host tests" OFF)
include(CTest)
if(BUILD_TESTING)
    # pixi run test: the tests, on this computer. They can only use code that doesn't use the platform, such as
    # src/drive.cpp: list those files here.
    #
    #   SOURCES       The tests' sources, and the files they test: files, and folders of them.
    #   LIBRARIES     Optional: what they use, found above, and the test framework.
    #   CXX_STANDARD  Optional: the C++ standard they compile with, 26 if left out.
    find_package(GTest REQUIRED)
    v5_test(robot-test SOURCES tests src/drive.cpp LIBRARIES GTest::gtest_main)
endif()

if(V5_TOOLCHAIN)
    # pixi v5 build: the program for V5, on the platform pixi.toml installs
    find_package(v5-platform REQUIRED)
    # Find each library you use here, such as find_package(RaidZeroLib-pros REQUIRED).

    #   SOURCES       Your program's sources: files, and folders of them.
    #   PLATFORM      The platform it runs on: v5::platform, the one pixi.toml installs.
    #   LIBRARIES     Optional: the libraries it uses, found above, such as RaidZeroLib-pros.
    #   ASSETS        Optional: files and folders to build into it, read with v5::asset<"file">().
    #   CXX_STANDARD  Optional: the C++ standard it compiles with, 26 if left out.
    v5_program(robot SOURCES src PLATFORM v5::platform)
endif()
