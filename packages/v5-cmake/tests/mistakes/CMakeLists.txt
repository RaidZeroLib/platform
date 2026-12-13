# Configuring with -DMISTAKE=<mistake> includes cases/<mistake>.cmake, which stops or configures as its comment says.
cmake_minimum_required(VERSION 4.0)
project(mistakes C CXX)
find_package(v5-cmake REQUIRED)
list(APPEND CMAKE_PREFIX_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../platform")
find_package(test-platform REQUIRED)
include(cases/${MISTAKE}.cmake)
