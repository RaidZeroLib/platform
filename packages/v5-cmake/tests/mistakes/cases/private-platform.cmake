# Stops: mistake links test::platform: pass it as v5_library(mistake PLATFORM test::platform)
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20)
target_link_libraries(mistake PRIVATE test::platform)
