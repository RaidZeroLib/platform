# v5_program creates a V5 executable and its tracked standalone upload image.

function(_v5_require_toolchain caller)
    if(NOT V5_TOOLCHAIN)
        message(FATAL_ERROR "${caller} is a program for V5, but this build doesn't use the V5 toolchain. Configure "
            "with `v5-cmake configure --mode v5`, or pass --toolchain \"$ENV{CONDA_PREFIX}/share/v5-toolchain/toolchain.cmake\". "
            "A build folder keeps the compiler it was first configured with, so add --fresh to reconfigure one.")
    endif()
endfunction()

# v5_program(name SOURCES ... [HEADERS ...] PLATFORM target [LIBRARIES ...] [ASSETS ...] [CXX_STANDARD n])
#
# The executable and the BIN share the top-level programs/ directory, including programs
# declared in subdirectories. Ninja tracks the BIN as a byproduct of linking the executable.
function(v5_program name)
    set(caller "v5_program(${name})")
    if(NOT name MATCHES "^[A-Za-z0-9_][A-Za-z0-9_.+-]*$" OR name MATCHES "^v5-bin-")
        message(FATAL_ERROR "${caller} has an invalid or reserved program name.")
    endif()
    set(binary_target "v5-bin-${name}")
    _v5_require_toolchain("${caller}")
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "PLATFORM;CXX_STANDARD" "SOURCES;HEADERS;ASSETS;LIBRARIES")
    _v5_arguments("${caller}" "${arg_UNPARSED_ARGUMENTS}" "${arg_KEYWORDS_MISSING_VALUES}")
    if(NOT arg_PLATFORM)
        message(FATAL_ERROR "${caller} needs PLATFORM, the platform it runs on, such as pros::kernel from rz-pros.")
    endif()
    _v5_require_platform("${caller}" ${arg_PLATFORM})
    # The platform links first, then the libraries
    set(libraries ${arg_PLATFORM} ${arg_LIBRARIES})
    _v5_executable("${caller}" ${name} "${arg_CXX_STANDARD}" "${arg_SOURCES}" "${arg_HEADERS}" "${libraries}")

    # Apply platform headers before any project headers appended by v5_precompile_headers.
    get_property(headers TARGET ${arg_PLATFORM} PROPERTY V5_PRECOMPILED_HEADERS)
    v5_precompile_headers(${name} ${headers})

    set(programs "${CMAKE_BINARY_DIR}/programs")
    set(binary "${programs}/${name}.bin")
    set_target_properties(${name} PROPERTIES
        OUTPUT_NAME "${name}" PREFIX "" SUFFIX .elf
        RUNTIME_OUTPUT_DIRECTORY "${programs}/$<0:>")
    if(arg_ASSETS)
        _v5_assets("${caller}" ${name} FALSE ${arg_ASSETS})
    endif()
    add_custom_command(TARGET ${name} POST_BUILD
        COMMAND "${CMAKE_OBJCOPY}" -O binary -R .hot_init "$<TARGET_FILE:${name}>" "${binary}"
        BYPRODUCTS "${binary}"
        VERBATIM)
    add_custom_target("${binary_target}" DEPENDS "${binary}")
    add_dependencies("${binary_target}" "${name}")
endfunction()
