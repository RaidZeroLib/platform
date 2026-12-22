# Argument handling, source discovery, and target settings shared by the public helpers.

function(_v5_arguments caller unparsed missing)
    if(unparsed)
        message(FATAL_ERROR "${caller} was given ${unparsed}: name sources with SOURCES.")
    endif()
    foreach(keyword IN LISTS missing)
        message(FATAL_ERROR "${caller} has ${keyword} with nothing after it.")
    endforeach()
endfunction()

function(_v5_path caller keyword path out)
    cmake_path(ABSOLUTE_PATH path BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" NORMALIZE OUTPUT_VARIABLE absolute)
    if(NOT EXISTS "${absolute}")
        message(FATAL_ERROR "${caller} has ${keyword} ${path}, which doesn't exist.")
    endif()
    set(${out} "${absolute}" PARENT_SCOPE)
endfunction()

# Resolve explicit files and source folders relative to the declaration's source directory.
# Reconfigure when matching files appear or disappear. Include nearby headers so source
# distribution can ship private headers alongside the translation units that use them.
function(_v5_sources caller out)
    set(source_extensions c cpp cc cxx c++ s S)
    set(header_extensions h hh hpp hxx h++ inc ipp)
    set(sources "")
    foreach(path IN LISTS ARGN)
        _v5_path("${caller}" SOURCES "${path}" absolute)
        if(IS_DIRECTORY "${absolute}")
            list(TRANSFORM source_extensions PREPEND "${absolute}/*." OUTPUT_VARIABLE patterns)
            file(GLOB_RECURSE found CONFIGURE_DEPENDS LIST_DIRECTORIES false ${patterns})
            if(NOT found)
                message(FATAL_ERROR "${caller} has SOURCES ${path}, which holds no sources.")
            endif()
            list(TRANSFORM header_extensions PREPEND "${absolute}/*." OUTPUT_VARIABLE patterns)
            file(GLOB_RECURSE headers CONFIGURE_DEPENDS LIST_DIRECTORIES false ${patterns})
            list(APPEND sources ${found} ${headers})
        else()
            list(APPEND sources "${absolute}")
        endif()
    endforeach()
    set(${out} ${sources} PARENT_SCOPE)
endfunction()

function(_v5_link caller target scope)
    foreach(library IN LISTS ARGN)
        # CMake rejects missing namespaced targets. A bare name becomes a linker flag.
        if(NOT TARGET "${library}" AND NOT library MATCHES "::")
            message(FATAL_ERROR "${caller} links ${library}, which isn't a target: find its package first.")
        endif()
    endforeach()
    target_link_libraries(${target} ${scope} ${ARGN})
endfunction()

function(_v5_target target)
    set_target_properties(${target} PROPERTIES
        C_STANDARD 23 CXX_SCAN_FOR_MODULES OFF EXPORT_COMPILE_COMMANDS ON)
    # Lists the compiler's own include folders in compile_commands.json so editors find the standard library.
    # GCC ignores -isystem for folders it already searches, so the build is unchanged.
    foreach(language C CXX)
        foreach(directory IN LISTS CMAKE_${language}_IMPLICIT_INCLUDE_DIRECTORIES)
            target_compile_options(${target} PRIVATE "$<$<COMPILE_LANGUAGE:${language}>:SHELL:-isystem \"${directory}\">")
        endforeach()
    endforeach()
endfunction()

function(_v5_set_standard target scope standard)
    # CMake validates the feature and propagates public requirements. The target property
    # also requests the declared level when the compiler defaults to a newer dialect.
    target_compile_features(${target} ${scope} cxx_std_${standard})
    if(NOT scope STREQUAL "INTERFACE")
        set_target_properties(${target} PROPERTIES CXX_STANDARD ${standard} CXX_STANDARD_REQUIRED ON)
    endif()
    # The package checker uses the declared minimum even for interface libraries.
    set_target_properties(${target} PROPERTIES V5_CXX_STANDARD ${standard})
endfunction()

function(_v5_executable caller name standard sources headers libraries)
    if(NOT sources)
        message(FATAL_ERROR "${caller} needs SOURCES, the files and folders of its sources, such as src.")
    endif()
    _v5_sources("${caller}" files ${sources})
    add_executable(${name} ${files})
    _v5_headers("${caller}" ${name} PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}" selected ${headers})
    _v5_link("${caller}" ${name} PRIVATE ${libraries})
    _v5_target(${name})
    if(NOT standard)
        set(standard 26)
    endif()
    _v5_set_standard(${name} PRIVATE ${standard})
endfunction()

function(_v5_defer function)
    # DEFER would otherwise expand the arguments in the top-level directory at execution.
    set(arguments "")
    foreach(argument IN LISTS ARGN)
        string(APPEND arguments " [[${argument}]]")
    endforeach()
    cmake_language(EVAL CODE "cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]] CALL ${function}${arguments})")
endfunction()
