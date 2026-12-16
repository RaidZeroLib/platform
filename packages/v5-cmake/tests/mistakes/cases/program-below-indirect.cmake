# Configures: CMake can raise the effective C++ standard to satisfy a dependency
include(helpers/newer.cmake)
add_library(wrapper INTERFACE IMPORTED)
target_link_libraries(wrapper INTERFACE newer)
v5_program(robot SOURCES extra/needs-cxx23.cpp CXX_STANDARD 20 PLATFORM test::platform LIBRARIES wrapper)
