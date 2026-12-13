# Would reach the library here, but not in a team's project
# Stops: mistake gets AUTHOR_DEFINITION from add_compile_definitions, which a team's project won't give it
add_compile_definitions(AUTHOR_DEFINITION)
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20)
