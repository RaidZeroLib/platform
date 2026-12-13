# Links a library that needs C++23, so CMake would raise mistake to it silently
# Stops: v5_library(mistake) has CXX_STANDARD 20, but links newer, which needs C++23: raise it to 23
include(helpers/newer.cmake)
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20 LIBRARIES newer)
