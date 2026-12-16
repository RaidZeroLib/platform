# Deferred checks for source distribution.

function(_v5_defer function)
    # DEFER would otherwise expand the arguments in the top-level directory at execution.
    set(arguments "")
    foreach(argument IN LISTS ARGN)
        string(APPEND arguments " [[${argument}]]")
    endforeach()
    cmake_language(EVAL CODE "cmake_language(DEFER DIRECTORY [[${CMAKE_SOURCE_DIR}]] CALL ${function}${arguments})")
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
