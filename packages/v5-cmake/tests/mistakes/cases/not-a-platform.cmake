# Stops: runs on helper, which isn't a platform
add_library(helper INTERFACE)
v5_program(robot SOURCES src/mistake.cpp PLATFORM helper)
