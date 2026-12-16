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

function(_v5_ship name file)
    get_property(owner GLOBAL PROPERTY "v5_shipped ${file}")
    if(owner AND NOT owner STREQUAL name)
        message(FATAL_ERROR "${name} ships ${file}, which ${owner} ships too: leave it out of one of them.")
    endif()
    set_property(GLOBAL PROPERTY "v5_shipped ${file}" ${name})
endfunction()

function(_v5_publish_library name sources headers)
    set(caller "v5_library(${name})")
    # Its sources and file go to share/<name>/, keeping their paths in the project, and its headers to include/. No two
    # libraries can ship the same file, since installing both would overwrite one with the other.
    set(shipped "")
    foreach(file IN LISTS sources CMAKE_CURRENT_LIST_FILE)
        cmake_path(ABSOLUTE_PATH file BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
        cmake_path(RELATIVE_PATH file BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE relative)
        if(relative MATCHES "^\\.\\./")
            message(FATAL_ERROR "${caller} ships ${file}, which is outside the project.")
        endif()
        cmake_path(GET relative PARENT_PATH directory)
        install(FILES "${file}" DESTINATION "share/${name}/${directory}" COMPONENT ${name})
        _v5_ship(${name} "${file}")
        list(APPEND shipped "${file}")
    endforeach()
    set_target_properties(${name} PROPERTIES V5_LIBRARY_SHIPPED "${shipped}")
    foreach(header IN LISTS headers)
        cmake_path(GET header PARENT_PATH directory)
        install(FILES "${CMAKE_CURRENT_SOURCE_DIR}/${header}" DESTINATION "${directory}" COMPONENT ${name})
        _v5_ship(${name} "${CMAKE_CURRENT_SOURCE_DIR}/${header}")
    endforeach()

    # The package's two files: share/<name>/CMakeLists.txt, which runs its file, and the config find_package runs
    set(package "${CMAKE_CURRENT_BINARY_DIR}/${name}-package")
    cmake_path(RELATIVE_PATH CMAKE_CURRENT_LIST_FILE BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}" OUTPUT_VARIABLE file)
    # A folder inherits the settings of the folder that adds it, so a team's add_compile_options, definitions, include
    # folders and flags would reach the library's sources: it compiles with only its author's settings. The cached flags
    # stay, with the toolchain's and any the whole build was configured with.
    configure_file("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/library-CMakeLists.txt.in" "${package}/CMakeLists.txt" @ONLY)
    install(FILES "${package}/CMakeLists.txt" DESTINATION "share/${name}" COMPONENT ${name})
    configure_file("${CMAKE_CURRENT_FUNCTION_LIST_DIR}/library-config.cmake.in" "${package}/${name}Config.cmake" @ONLY)
    install(FILES "${package}/${name}Config.cmake" DESTINATION "share/cmake/${name}" COMPONENT ${name})
    # Lets find_package(${name}) in this project's other libraries find this one, as it finds the installed package
    file(WRITE "${CMAKE_FIND_PACKAGE_REDIRECTS_DIR}/${name}Config.cmake" "")
    # Checks the library once the whole project has configured, after anything else has changed it
    _v5_defer(_v5_library_check ${name})
endfunction()
