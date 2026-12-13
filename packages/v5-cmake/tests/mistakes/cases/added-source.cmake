# Stops: extra.cpp, which doesn't ship with it
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20)
target_sources(mistake PRIVATE extra/extra.cpp)
