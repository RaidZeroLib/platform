# Configures: CMake can raise the effective C++ standard to satisfy a dependency
include(helpers/newer.cmake)
v5_program(robot SOURCES extra/needs-cxx23.cpp CXX_STANDARD 20 PLATFORM test::platform LIBRARIES newer)
