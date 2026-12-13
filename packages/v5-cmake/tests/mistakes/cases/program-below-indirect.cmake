# Links newer through a plain CMake target, so the check has to follow the link
# Stops: v5_program(robot) has CXX_STANDARD 20, but links wrapper, which needs C++23 through newer
include(helpers/newer.cmake)
add_library(wrapper INTERFACE IMPORTED)
target_link_libraries(wrapper INTERFACE newer)
v5_program(robot SOURCES src/mistake.cpp CXX_STANDARD 20 PLATFORM test::platform LIBRARIES wrapper)
