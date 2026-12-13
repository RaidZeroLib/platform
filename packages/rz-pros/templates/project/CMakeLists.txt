cmake_minimum_required(VERSION 4.0)
project(robot C CXX)

# Add compile flags for your own code here, such as add_compile_options(-Wall -Wextra).

# Find each library you use here, such as find_package(RaidZeroLib-pros REQUIRED).
find_package(v5-cmake REQUIRED)
find_package(rz-pros REQUIRED)

#   SOURCES       Your program's sources: files, and folders of them.
#   PLATFORM      The platform it runs on: PROS.
#   LIBRARIES     Optional: the libraries it uses, found above, such as RaidZeroLib-pros.
#   ASSETS        Optional: files and folders to build into it, read with v5::asset<"file">().
#   CXX_STANDARD  Optional: the C++ standard it compiles with, 26 if left out.
v5_program(robot SOURCES src PLATFORM pros::kernel)
