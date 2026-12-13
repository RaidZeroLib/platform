include_guard(GLOBAL)
add_library(v5-sdk-mock STATIC EXCLUDE_FROM_ALL
    "${CMAKE_CURRENT_LIST_DIR}/src/functions.cpp"
    "${CMAKE_CURRENT_LIST_DIR}/src/sdk.cpp")
add_library(v5::sdk ALIAS v5-sdk-mock)
target_include_directories(v5-sdk-mock PUBLIC "${CMAKE_CURRENT_LIST_DIR}/include")
target_compile_features(v5-sdk-mock PUBLIC cxx_std_20)
target_compile_options(v5-sdk-mock PRIVATE -w)
set_target_properties(v5-sdk-mock PROPERTIES SYSTEM ON)
