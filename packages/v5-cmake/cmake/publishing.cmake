# Source distribution, package configuration, and ownership of installed files.

function(_v5_register_library_file name file)
    # Consumers replay this file, which must declare just one library.
    if(file STREQUAL "${CMAKE_CURRENT_SOURCE_DIR}/CMakeLists.txt")
        message(FATAL_ERROR "v5_library(${name}) ships the file that calls it, so call it from its own file, "
            "such as library.cmake, and include that from CMakeLists.txt.")
    endif()
    get_property(previous GLOBAL PROPERTY "v5_library ${file}")
    if(previous)
        message(FATAL_ERROR "v5_library(${name}) is in the same file as v5_library(${previous}), but each library "
            "ships its own file: give ${name} its own file, such as ${name}.cmake.")
    endif()
    set_property(GLOBAL PROPERTY "v5_library ${file}" ${name})
endfunction()

# A source can ship in multiple components when each gets its own destination.
function(_v5_install_file name file directory)
    cmake_path(ABSOLUTE_PATH file BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" NORMALIZE)
    cmake_path(GET file FILENAME filename)
    cmake_path(SET destination NORMALIZE "${directory}/${filename}")
    set(key "v5_install ${destination}")
    get_property(owner GLOBAL PROPERTY "${key}")
    if(NOT "${owner}" STREQUAL "")
        get_property(previous GLOBAL PROPERTY "${key} source")
        if(owner STREQUAL name AND previous STREQUAL file)
            return()
        endif()
        message(FATAL_ERROR "${name} would install ${file} to ${destination}, already claimed by ${owner} "
            "for ${previous}.")
    endif()
    set_property(GLOBAL PROPERTY "${key}" "${name}")
    set_property(GLOBAL PROPERTY "${key} source" "${file}")
    install(FILES "${file}" DESTINATION "${directory}" COMPONENT "${name}")
endfunction()

function(_v5_publish_library name sources headers assets)
    set(caller "v5_library(${name})")
    # Keep project-relative paths under share/<name>/ and install public headers under include/.
    set(shipped "")
    foreach(file IN LISTS sources assets CMAKE_CURRENT_LIST_FILE)
        cmake_path(ABSOLUTE_PATH file BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
        cmake_path(RELATIVE_PATH file BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE relative)
        if(relative MATCHES "^\\.\\./")
            message(FATAL_ERROR "${caller} ships ${file}, which is outside the project.")
        endif()
        cmake_path(GET relative PARENT_PATH directory)
        _v5_install_file(${name} "${file}" "share/${name}/${directory}")
        list(APPEND shipped "${file}")
    endforeach()
    set_target_properties(${name} PROPERTIES V5_LIBRARY_SHIPPED "${shipped}")
    set(installed_headers "")
    foreach(file IN LISTS headers)
        string(REGEX REPLACE "^include/" "" header "${file}")
        cmake_path(GET header PARENT_PATH directory)
        _v5_install_file(${name} "${file}" "include/${directory}")
        list(APPEND installed_headers "include/${header}")
    endforeach()

    # The package's two files: share/<name>/CMakeLists.txt, which runs its file, and the config find_package runs
    set(package "${CMAKE_CURRENT_BINARY_DIR}/${name}-package")
    cmake_path(RELATIVE_PATH CMAKE_CURRENT_LIST_FILE BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE file)
    # A folder inherits the settings of the folder that adds it, so a team's add_compile_options, definitions, include
    # folders and flags would reach the library's sources: it compiles with only its author's settings. The cached flags
    # stay, with the toolchain's and any the whole build was configured with.
    configure_file("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/templates/library-CMakeLists.txt.in" "${package}/CMakeLists.txt" @ONLY)
    _v5_install_file(${name} "${package}/CMakeLists.txt" "share/${name}")
    configure_file("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/templates/library-config.cmake.in" "${package}/${name}Config.cmake" @ONLY)
    _v5_install_file(${name} "${package}/${name}Config.cmake" "share/cmake/${name}")
    # Lets find_package(${name}) in this project's other libraries find this one, as it finds the installed package
    file(WRITE "${CMAKE_FIND_PACKAGE_REDIRECTS_DIR}/${name}Config.cmake" "")
    # Checks the library once the whole project has configured, after anything else has changed it
    _v5_defer(_v5_library_check ${name})
endfunction()

# A downstream build cannot see sources and target dependencies omitted from the shipped declaration.
# The independent consumer checks whether the code relies on author-only includes or definitions.
function(_v5_library_check name)
    get_target_property(file ${name} V5_LIBRARY_FILE)
    get_target_property(directory ${name} SOURCE_DIR)
    get_target_property(shipped ${name} V5_LIBRARY_SHIPPED)
    get_property(sources TARGET ${name} PROPERTY SOURCES)
    foreach(source IN LISTS sources)
        cmake_path(ABSOLUTE_PATH source BASE_DIRECTORY "${directory}")
        cmake_path(IS_PREFIX CMAKE_BINARY_DIR "${source}" generated)
        if(NOT source MATCHES "\\$<" AND NOT generated AND NOT source IN_LIST shipped)
            message(FATAL_ERROR "${name} has the source ${source}, which doesn't ship with it: pass it to "
                "v5_library(${name}) in ${file}.")
        endif()
    endforeach()
    get_property(links TARGET ${name} PROPERTY LINK_LIBRARIES)
    get_property(interface_links TARGET ${name} PROPERTY INTERFACE_LINK_LIBRARIES)
    foreach(link IN LISTS links interface_links)
        if(TARGET "${link}")
            get_target_property(imported ${link} IMPORTED)
            get_target_property(library_file ${link} V5_LIBRARY_FILE)
            if(NOT imported AND NOT library_file)
                message(FATAL_ERROR "${name} links ${link}, which a team's project won't have: link packages from "
                    "find_package, or libraries from v5_library.")
            endif()
        endif()
    endforeach()
endfunction()
