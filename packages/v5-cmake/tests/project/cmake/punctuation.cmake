find_package(v5-cmake REQUIRED)
v5_library(punctuation HEADERS include/punctuation CXX_STANDARD 17
    COMPILE_DEFINITIONS PUNCTUATION_ENABLED=1)
