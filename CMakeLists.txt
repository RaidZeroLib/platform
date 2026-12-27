cmake_minimum_required(VERSION 4.0)
project(platform-tests LANGUAGES C CXX)

include(CTest)
if(BUILD_TESTING)
    file(GLOB suites CONFIGURE_DEPENDS RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}"
        "packages/*/tests/CMakeLists.txt")
    foreach(suite IN LISTS suites)
        cmake_path(GET suite PARENT_PATH dir)
        add_subdirectory("${dir}")
    endforeach()
endif()
