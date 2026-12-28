# This file ships with the library. Declare all dependencies here so users can build it.
find_package(v5-cmake REQUIRED)

# Required
#   HEADERS              Public headers or directories to ship. Include paths omit a leading include/.
#   CXX_STANDARD         Minimum C++ standard needed to use the library.
#
# Optional
#   SOURCES              Source files or directories to ship. Omit for a header-only library.
#   LIBRARIES            CMake targets the library depends on.
#   ASSETS               Asset files or directories for #embed, such as "assets/{{name}}/file".
#   COMPILE_OPTIONS      Compiler flags for the library and its consumers, such as -freflection.
#   COMPILE_DEFINITIONS  Preprocessor definitions for the library and its consumers, such as FEATURE=1.
#   LINK_OPTIONS         Linker flags for the final executable, such as -Wl,--wrap=malloc.
v5_library({{name}} SOURCES src/{{name}} HEADERS include/{{name}} CXX_STANDARD 20)
