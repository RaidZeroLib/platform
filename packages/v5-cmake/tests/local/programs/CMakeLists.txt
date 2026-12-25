v5_program(first PLATFORM platform SOURCES main.cpp helper.c LIBRARIES shared)
v5_precompile_headers(first <extra.hpp>)
v5_link_options(first -Wl,-Map=first.map)
v5_program(second PLATFORM platform SOURCES main.cpp LIBRARIES shared)
