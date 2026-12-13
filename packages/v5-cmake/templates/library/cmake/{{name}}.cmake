# This file is shipped to users for them to build the library, so declare all dependencies below:
find_package(v5-cmake REQUIRED)

#   SOURCES       The sources that ship. Leave it out for a header-only library.
#   HEADERS       The headers that ship.
#   CXX_STANDARD  Minimum required C++ standard.
#   LIBRARIES     Optional: dependencies it uses, found above, such as Au::au.
#   ASSETS        Optional: extra files and folders to embed, read with v5::asset<"{{name}}", "file">().
v5_library({{name}} SOURCES src/{{name}} HEADERS include/{{name}} CXX_STANDARD 20)
