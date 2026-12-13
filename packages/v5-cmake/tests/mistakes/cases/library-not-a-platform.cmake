# Stops: v5_library(mistake) runs on helper, which isn't a platform
add_library(helper INTERFACE IMPORTED)
v5_library(mistake SOURCES src HEADERS include/mistake CXX_STANDARD 20 PLATFORM helper)
