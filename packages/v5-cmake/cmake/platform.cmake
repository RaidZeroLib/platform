# v5_platform(target [PRECOMPILED_HEADERS ...])
# Programs precompile these C++ headers before their own. Paths are relative to the declaring file.
function(v5_platform target)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "" "PRECOMPILED_HEADERS")
    if(arg_UNPARSED_ARGUMENTS OR arg_KEYWORDS_MISSING_VALUES)
        message(FATAL_ERROR "Expected v5_platform(${target} [PRECOMPILED_HEADERS ...])")
    endif()

    set(headers "")
    foreach(header IN LISTS arg_PRECOMPILED_HEADERS)
        if(NOT header MATCHES "^<.+>$")
            cmake_path(ABSOLUTE_PATH header BASE_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}" NORMALIZE)
        endif()
        list(APPEND headers "${header}")
    endforeach()
    set_target_properties(${target} PROPERTIES
        INTERFACE_V5_PLATFORM ${target}
        COMPATIBLE_INTERFACE_STRING V5_PLATFORM
        V5_PRECOMPILED_HEADERS "${headers}")
endfunction()

function(_v5_require_platform caller platform)
    if(NOT TARGET ${platform})
        message(FATAL_ERROR "${caller} runs on ${platform}, which isn't a target: find its package first, such as "
            "find_package(rz-pros) for pros::kernel.")
    endif()
    get_target_property(name ${platform} INTERFACE_V5_PLATFORM)
    if(NOT name)
        message(FATAL_ERROR "${caller} runs on ${platform}, which isn't a platform: pass libraries as LIBRARIES, "
            "and make platforms with v5_platform.")
    endif()
    if(ARGC GREATER 2)
        set(${ARGV2} ${name} PARENT_SCOPE)
    endif()
endfunction()

function(_v5_library_platform_check name)
    get_property(links TARGET ${name} PROPERTY LINK_LIBRARIES)
    get_property(interface_links TARGET ${name} PROPERTY INTERFACE_LINK_LIBRARIES)
    get_target_property(own ${name} V5_LIBRARY_PLATFORM)
    foreach(link IN LISTS links interface_links)
        if(TARGET "${link}")
            # Platforms are linked only with PLATFORM, which passes them on to programs, so they agree on one
            get_target_property(platform ${link} INTERFACE_V5_PLATFORM)
            if(platform AND NOT platform STREQUAL own)
                if(own)
                    message(FATAL_ERROR "${name} links ${link}, but it's built for ${own}: a library has one platform.")
                endif()
                message(FATAL_ERROR "${name} links ${link}: pass it as v5_library(${name} PLATFORM ${link}).")
            endif()
        endif()
    endforeach()
endfunction()
