# Stops: links nothing::here, which isn't a target: find its package first, such as find_package(nothing)
v5_program(robot SOURCES src/mistake.cpp PLATFORM test::platform LIBRARIES nothing::here)
