# Stops: src, which doesn't ship with it
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20)
target_include_directories(mistake PRIVATE src)
