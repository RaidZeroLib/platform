# Configures: each library installs the shared source in its own directory
v5_library(mistake SOURCES src/mistake.cpp HEADERS include/mistake CXX_STANDARD 20)
include(helpers/source-reuse.cmake)
