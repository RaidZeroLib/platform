# Starts with include/, but leaves it
# Stops: has HEADERS include/../src, which isn't in include/
v5_library(mistake SOURCES src HEADERS include/../src CXX_STANDARD 20)
