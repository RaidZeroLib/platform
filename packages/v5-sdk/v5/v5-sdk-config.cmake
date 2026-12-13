include_guard(GLOBAL)
add_library(v5::sdk INTERFACE IMPORTED GLOBAL)
target_include_directories(v5::sdk INTERFACE "${CMAKE_CURRENT_LIST_DIR}/include")
