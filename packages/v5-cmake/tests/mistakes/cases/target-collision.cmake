# A target of the project's own with the name of an installed library
# Stops: find_package(greeter) found the library greeter, but this project already has a target named greeter
add_library(greeter INTERFACE)
find_package(greeter REQUIRED)
