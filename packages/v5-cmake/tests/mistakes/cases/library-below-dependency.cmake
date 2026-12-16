# Configures: CMake can raise the effective C++ standard to satisfy a dependency
include(helpers/newer.cmake)
v5_library(mistake SOURCES extra/needs-cxx23.cpp HEADERS include/mistake CXX_STANDARD 20 LIBRARIES newer)
get_target_property(minimum mistake CXX_STANDARD)
if(NOT minimum STREQUAL "20")
    message(FATAL_ERROR "The library's declared minimum should remain C++20")
endif()
