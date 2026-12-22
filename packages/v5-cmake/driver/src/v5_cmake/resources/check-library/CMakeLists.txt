cmake_minimum_required(VERSION 4.0)
project(check C CXX)
set(CMAKE_DISABLE_PRECOMPILE_HEADERS ON)

find_package("${LIBRARY}" CONFIG REQUIRED)
cmake_path(IS_PREFIX V5_CHECK_PREFIX "${${LIBRARY}_DIR}" NORMALIZE inside)
if(NOT inside)
    message(FATAL_ERROR "find_package(${LIBRARY}) found ${${LIBRARY}_DIR}, which isn't in ${V5_CHECK_PREFIX}.")
endif()

if(TARGET "${LIBRARY}")
    get_property(is_v5_library TARGET "${LIBRARY}" PROPERTY V5_LIBRARY_FILE SET)
endif()
if(NOT is_v5_library)
    message(FATAL_ERROR "${LIBRARY} does not provide a v5_library target")
endif()

set(sources "${CMAKE_CURRENT_BINARY_DIR}/empty.cpp")
file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/empty.cpp" "")
get_target_property(headers ${LIBRARY} V5_LIBRARY_HEADERS)
foreach(header IN LISTS headers)
    # Not .inc or .ipp. They're pieces of another header, so they don't compile alone.
    if(header MATCHES "\\.(h|hh|hpp|hxx|h\\+\\+)$")
        cmake_path(RELATIVE_PATH header BASE_DIRECTORY "${V5_CHECK_PREFIX}/include" OUTPUT_VARIABLE relative)
        set(source "${CMAKE_CURRENT_BINARY_DIR}/headers/${relative}.cpp")
        file(WRITE "${source}" "#include \"${relative}\"\n")
        list(APPEND sources "${source}")
    endif()
endforeach()

add_library(check OBJECT ${sources})
get_target_property(standard ${LIBRARY} V5_CXX_STANDARD)
set_target_properties(check PROPERTIES CXX_STANDARD ${standard} CXX_STANDARD_REQUIRED ON)
target_link_libraries(check PRIVATE ${LIBRARY})

# Build the installed sources as well as the standalone header checks.
set_property(TARGET ${LIBRARY} PROPERTY EXCLUDE_FROM_ALL FALSE)
