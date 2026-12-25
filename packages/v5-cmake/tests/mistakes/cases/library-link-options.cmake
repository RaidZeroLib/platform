v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20)
v5_link_options(mistake -Wl,--gc-sections)
