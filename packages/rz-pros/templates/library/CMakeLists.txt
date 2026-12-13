cmake_minimum_required(VERSION 4.0)
project({{name}} C CXX)

# Add compile flags for your own code here, such as add_compile_options(-Wall -Wextra).

# Include all the libraries here:
include(cmake/{{name}}.cmake)

# An example program using the library, for trying it on a robot. It doesn't ship.
#
#   SOURCES       Your program's sources: files, and folders of them.
#   PLATFORM      The platform it runs on: PROS.
#   LIBRARIES     Optional: the libraries it uses, found above, such as this library.
#   ASSETS        Optional: files and folders to build into it, read with v5::asset<"file">().
#   CXX_STANDARD  Optional: the C++ standard it compiles with, 26 if left out.
v5_program(example SOURCES src/main.cpp PLATFORM pros::kernel LIBRARIES {{name}})
