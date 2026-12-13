# Stops: v5_program(robot) has CXX_STANDARD 20, but links newer, which needs C++23
include(helpers/newer.cmake)
v5_program(robot SOURCES src/mistake.cpp CXX_STANDARD 20 PLATFORM test::platform LIBRARIES newer)
