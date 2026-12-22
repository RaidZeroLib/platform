# v5_test adds a host executable and CTest test. The project enables CTest.

# v5_test(name SOURCES ... [HEADERS ...] [LIBRARIES ...] [CXX_STANDARD n])
function(v5_test name)
    set(caller "v5_test(${name})")
    if(V5_TOOLCHAIN)
        message(FATAL_ERROR "${caller} is a test that runs on this computer, but this build uses the V5 toolchain. "
            "Configure without it, in a separate host environment with `v5-cmake test`.")
    endif()
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "CXX_STANDARD" "SOURCES;HEADERS;LIBRARIES")
    _v5_arguments("${caller}" "${arg_UNPARSED_ARGUMENTS}" "${arg_KEYWORDS_MISSING_VALUES}")
    _v5_executable("${caller}" ${name} "${arg_CXX_STANDARD}" "${arg_SOURCES}" "${arg_HEADERS}" "${arg_LIBRARIES}")
    add_test(NAME ${name} COMMAND ${name})
endfunction()
