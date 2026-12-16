# Configures: an author may set definitions for other targets in this directory
add_compile_definitions(AUTHOR_DEFINITION)
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20)
