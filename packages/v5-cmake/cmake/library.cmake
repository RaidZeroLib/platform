# v5_library creates a local, distributable, or installed source library.

# v5_library(name [LOCAL] [SOURCES ...] [HEADERS ...] [CXX_STANDARD n]
#            [PLATFORM target] [LIBRARIES ...] [ASSETS ...])
#
# Without SOURCES the target is header-only. A distributable library declares HEADERS
# and CXX_STANDARD in a file of its own, which installed consumers run again.
# LOCAL keeps the target in this build. HEADERS are optional and CXX_STANDARD defaults to 26.

function(v5_library name)
    set(caller "v5_library(${name})")
    cmake_parse_arguments(PARSE_ARGV 1 arg "LOCAL" "PLATFORM;CXX_STANDARD" "SOURCES;HEADERS;ASSETS;LIBRARIES")
    _v5_arguments("${caller}" "${arg_UNPARSED_ARGUMENTS}" "${arg_KEYWORDS_MISSING_VALUES}")
    # An installed library runs the same declaration as its producer.
    set(publish FALSE)
    if(NOT arg_LOCAL AND NOT DEFINED V5_LIBRARY_INCLUDE)
        set(publish TRUE)
        _v5_register_library_file(${name} "${CMAKE_CURRENT_LIST_FILE}")
    endif()
    if(NOT arg_LOCAL AND NOT arg_HEADERS)
        message(FATAL_ERROR "${caller} needs HEADERS, the files and folders of include/ it ships, such as "
            "include/${name}.")
    endif()
    if(NOT arg_CXX_STANDARD)
        if(NOT arg_LOCAL)
            message(FATAL_ERROR "${caller} needs CXX_STANDARD, the oldest C++ standard its code needs, such as 20.")
        endif()
        set(arg_CXX_STANDARD 26)
    endif()
    if(arg_ASSETS AND NOT arg_SOURCES)
        message(FATAL_ERROR "${caller} has ASSETS but no SOURCES: a header-only library has nothing to link them "
            "into.")
    endif()
    # The target, with its standard, platform, libraries and assets
    set(sources "")
    if(NOT arg_SOURCES)
        add_library(${name} INTERFACE)
        set(scope INTERFACE)
    else()
        _v5_sources("${caller}" sources ${arg_SOURCES})
        add_library(${name} STATIC ${sources})
        # The include folders of the project's own folder don't reach it in a team's project, so they don't here either,
        # and it compiles the same in both
        if(NOT arg_LOCAL)
            set_target_properties(${name} PROPERTIES INCLUDE_DIRECTORIES "")
        endif()
        set(scope PUBLIC)
        _v5_target(${name})
    endif()
    _v5_set_standard(${name} ${scope} ${arg_CXX_STANDARD})
    set(platform "")
    if(arg_PLATFORM)
        _v5_require_platform("${caller}" ${arg_PLATFORM} platform)
        target_link_libraries(${name} ${scope} ${arg_PLATFORM})
    endif()
    _v5_link("${caller}" ${name} ${scope} ${arg_LIBRARIES})
    set_target_properties(${name} PROPERTIES V5_LIBRARY_PLATFORM "${platform}")
    if(NOT arg_LOCAL)
        set_target_properties(${name} PROPERTIES V5_LIBRARY_FILE "${CMAKE_CURRENT_LIST_FILE}")
    endif()
    _v5_defer(_v5_library_platform_check ${name})
    if(arg_ASSETS)
        _v5_assets("${caller}" ${name} "${publish}" ${arg_ASSETS})
    endif()

    # The headers it ships, in the project or, in a team's project, in the prefix. Each must be in include/.
    if(DEFINED V5_LIBRARY_INCLUDE AND NOT arg_LOCAL)
        set(include_root "${V5_LIBRARY_INCLUDE}")
    else()
        set(include_root "${CMAKE_CURRENT_SOURCE_DIR}/include")
    endif()
    cmake_path(GET include_root PARENT_PATH root)
    target_include_directories(${name} ${scope} "${include_root}")
    set(headers "")
    foreach(path IN LISTS arg_HEADERS)
        cmake_path(ABSOLUTE_PATH path BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" NORMALIZE OUTPUT_VARIABLE absolute)
        cmake_path(RELATIVE_PATH absolute BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE relative)
        if(NOT relative MATCHES "^include(/|$)")
            message(FATAL_ERROR "${caller} has HEADERS ${path}, which isn't in include/: a team's project includes "
                "them from there.")
        endif()
        if(IS_DIRECTORY "${root}/${relative}")
            file(GLOB_RECURSE found CONFIGURE_DEPENDS RELATIVE "${root}" "${root}/${relative}/*")
            list(APPEND headers ${found})
        elseif(EXISTS "${root}/${relative}")
            list(APPEND headers "${relative}")
        else()
            message(FATAL_ERROR "${caller} has HEADERS ${path}, which doesn't exist.")
        endif()
    endforeach()
    list(TRANSFORM headers PREPEND "${root}/" OUTPUT_VARIABLE paths)
    # For the independent library checker, which compiles each header on its own
    set_target_properties(${name} PROPERTIES V5_LIBRARY_HEADERS "${paths}")

    if(publish)
        _v5_publish_library(${name} "${sources}" "${headers}")
    endif()
endfunction()
