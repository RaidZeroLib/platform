cmake_minimum_required(VERSION 4.0)
project(consumer C CXX)
find_package(v5-cmake REQUIRED)
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../platform")
# The team's own settings, which the libraries don't get: greeter's source stops if they do. Its header has what -Wundef
# warns about, so the team's sources build only if it's a system header.
add_compile_options(-Wundef -Werror)
add_compile_definitions(TEAM_DEFINITION)
include_directories(team-include)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -DTEAM_FLAG")
find_package(test-platform REQUIRED)
find_package(greeter REQUIRED)
find_package(sign REQUIRED)
v5_program(consumer SOURCES src PLATFORM test::platform LIBRARIES greeter::greeter sign)
