# Private settings for a program, compiled library or test. Keep development-only calls
# in the project's CMakeLists.txt so they stay out of installed library declarations.

# v5_compile_options(robot -Wall -Wextra)
function(v5_compile_options target)
    target_compile_options(${target} PRIVATE ${ARGN})
endfunction()

# v5_compile_definitions(robot RZ_LOGGING=1)
function(v5_compile_definitions target)
    target_compile_definitions(${target} PRIVATE ${ARGN})
endfunction()

# v5_link_options(robot -Wl,--wrap=malloc)
function(v5_link_options target)
    get_target_property(type ${target} TYPE)
    if(NOT type STREQUAL "EXECUTABLE")
        message(FATAL_ERROR "v5_link_options(${target}) is for programs and tests. A library is linked as part of one, "
            "so set the options there.")
    endif()
    target_link_options(${target} PRIVATE ${ARGN})
endfunction()

# v5_precompile_headers(robot <lemlib/api.hpp> include/robot.hpp)
# Append C++ headers in order. Angle includes use the target's search path.
function(v5_precompile_headers target)
    foreach(header IN LISTS ARGN)
        if(header MATCHES "^<(.+)>$")
            set(header "${CMAKE_MATCH_1}")
        else()
            cmake_path(ABSOLUTE_PATH header NORMALIZE)
        endif()
        target_precompile_headers(${target} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:<${header}$<ANGLE-R>>")
    endforeach()
endfunction()
