# Creates a project or library from a template, as `pixi v5 new` does and a template package's test should:
#
#   cmake -DTEMPLATE=<template folder> -DDESTINATION=<folder> -DNAME=<name> -P "$CONDA_PREFIX/share/v5-templates/new.cmake"
#
# A package ships its templates in share/<package>/templates/<kind>. Each {{name}} becomes NAME and each {{package}} its
# lowercase form, a package's name, in the names of files and folders, and in each text file. Other files are copied as
# they are. DESTINATION must be empty or not exist.
cmake_minimum_required(VERSION 4.0)

foreach(argument TEMPLATE DESTINATION NAME)
    if(NOT ${argument})
        message(FATAL_ERROR "new.cmake needs -DTEMPLATE=<folder>, -DDESTINATION=<folder> and -DNAME=<name>.")
    endif()
endforeach()
cmake_path(ABSOLUTE_PATH TEMPLATE NORMALIZE)
cmake_path(ABSOLUTE_PATH DESTINATION NORMALIZE)
if(NOT IS_DIRECTORY "${TEMPLATE}")
    message(FATAL_ERROR "new.cmake found no template folder ${TEMPLATE}.")
endif()
if(EXISTS "${DESTINATION}")
    file(GLOB existing "${DESTINATION}/*" "${DESTINATION}/.*")
    if(existing)
        message(FATAL_ERROR "new.cmake can't create ${NAME} in ${DESTINATION}, which isn't empty.")
    endif()
endif()

string(TOLOWER "${NAME}" package)

function(fill text output)
    string(REPLACE "{{name}}" "${NAME}" text "${text}")
    string(REPLACE "{{package}}" "${package}" text "${text}")
    set(${output} "${text}" PARENT_SCOPE)
endfunction()

file(MAKE_DIRECTORY "${DESTINATION}")
file(GLOB_RECURSE paths LIST_DIRECTORIES true RELATIVE "${TEMPLATE}" "${TEMPLATE}/*")
list(SORT paths)
foreach(path IN LISTS paths)
    fill("${path}" target)
    set(source "${TEMPLATE}/${path}")
    set(target "${DESTINATION}/${target}")
    if(IS_DIRECTORY "${source}")
        file(MAKE_DIRECTORY "${target}")
        continue()
    endif()
    # Copying first keeps the file's permissions, such as a script's
    file(COPY_FILE "${source}" "${target}")
    # A file CMake can't hold as text, such as one with a null byte, reads short: it stays as it was copied
    file(READ "${source}" content)
    file(SIZE "${source}" size)
    string(LENGTH "${content}" length)
    if(length EQUAL size AND content MATCHES "{{(name|package)}}")
        fill("${content}" content)
        file(WRITE "${target}" "${content}")
    endif()
endforeach()
