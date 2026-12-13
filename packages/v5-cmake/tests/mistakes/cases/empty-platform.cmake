# PLATFORM with nothing after it, which would make a library with no platform
# Stops: v5_library(mistake) has PLATFORM with nothing after it
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20 PLATFORM)
