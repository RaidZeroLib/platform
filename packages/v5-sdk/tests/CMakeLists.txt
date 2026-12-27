cmake_minimum_required(VERSION 4.0)
project(v5-sdk-mock-tests C CXX)

find_package(v5-sdk REQUIRED)
find_package(GTest REQUIRED)
set_target_properties(v5-sdk-mock PROPERTIES SYSTEM OFF)
add_compile_options(-Wall -Wextra -Werror)

enable_testing()
include(GoogleTest)
add_executable(${PROJECT_NAME} src/mock.cpp src/caller.c)
target_link_libraries(${PROJECT_NAME} PRIVATE v5::sdk GTest::gtest_main)
gtest_discover_tests(${PROJECT_NAME} TEST_PREFIX "v5-sdk.")

get_target_property(sources v5-sdk-mock SOURCES)
add_library(${PROJECT_NAME}-warnings OBJECT ${sources})
target_link_libraries(${PROJECT_NAME}-warnings PRIVATE v5::sdk)
