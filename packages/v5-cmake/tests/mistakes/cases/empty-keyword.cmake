# SOURCES with nothing after it, which would make a header-only library
# Stops: v5_library(mistake) has SOURCES with nothing after it
v5_library(mistake HEADERS include/mistake CXX_STANDARD 20 SOURCES)
