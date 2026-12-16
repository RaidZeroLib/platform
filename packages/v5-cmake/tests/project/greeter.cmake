find_package(v5-cmake REQUIRED)
find_package(test-platform REQUIRED)
find_package(punctuation REQUIRED)
v5_library(greeter SOURCES src/greeter "${CMAKE_CURRENT_SOURCE_DIR}/src/shared/identity.cpp"
    HEADERS include/greeter/greeter.hpp ASSETS static/greeter CXX_STANDARD 20
    PLATFORM test::platform LIBRARIES punctuation)
target_compile_definitions(greeter PRIVATE GREETING="Hello from a library" PUBLIC GREETER_STANDARD=202002L)
