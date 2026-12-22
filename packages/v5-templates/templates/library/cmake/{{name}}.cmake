# This file ships with the library. Declare all dependencies here so users can build it.
find_package(v5-cmake REQUIRED)
find_package(v5-platform REQUIRED)

#   HEADERS       Public files or directories to ship. Paths drop a leading include/ only.
#   CXX_STANDARD  Minimum C++ standard required by this library.
#   SOURCES       Source files or directories to ship. Omit for a header-only library.
#   PLATFORM      The platform target selected by the Pixi environment. Omit for portable libraries.
#   LIBRARIES     Optional targets to link.
#   ASSETS        Optional files or directories to embed. Read with v5::asset<"{{name}}", "file">().
v5_library({{name}} SOURCES src/{{name}} HEADERS include/{{name}} CXX_STANDARD 20 PLATFORM v5::platform)
