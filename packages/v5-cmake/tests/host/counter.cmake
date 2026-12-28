find_package(v5-cmake REQUIRED)
v5_library(counter HEADERS include/counter public ASSETS assets/counter counter/count.txt CXX_STANDARD 26)
