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
        message(FATAL_ERROR "${caller} needs HEADERS, the public files and folders it ships, such as "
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

    set(root "${CMAKE_CURRENT_SOURCE_DIR}")
    if(DEFINED V5_LIBRARY_INCLUDE AND NOT arg_LOCAL)
        cmake_path(GET V5_LIBRARY_INCLUDE PARENT_PATH root)
        # Installed packages share a prefix. Use the exact files the author shipped.
        if(DEFINED V5_INSTALLED_HEADERS)
            set(arg_HEADERS "${V5_INSTALLED_HEADERS}")
        endif()
    endif()
    _v5_headers("${caller}" ${name} ${scope} "${root}" headers ${arg_HEADERS})
    list(TRANSFORM headers PREPEND "${root}/" OUTPUT_VARIABLE paths)
    set_property(TARGET ${name} PROPERTY V5_LIBRARY_HEADERS "${paths}")
    if(publish)
        _v5_publish_library(${name} "${sources}" "${headers}")
    endif()
endfunction()
