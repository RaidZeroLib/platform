set(V5_TOOLCHAIN test)
v5_program(robot SOURCES src/mistake.cpp PLATFORM test::platform LIBRARIES missing_library)
