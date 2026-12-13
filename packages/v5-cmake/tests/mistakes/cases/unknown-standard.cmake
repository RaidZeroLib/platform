# Stops: has CXX_STANDARD 21, which isn't a C++ standard this compiler supports
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 21)
