# Compatibility entry point for existing library recipes.
cmake_minimum_required(VERSION 4.0)
if(NOT PREFIX)
    message(FATAL_ERROR "check-library.cmake needs -DPREFIX=<the prefix the libraries are installed in>.")
endif()

cmake_path(GET CMAKE_CURRENT_LIST_DIR PARENT_PATH share)
cmake_path(GET share PARENT_PATH tools)
find_program(driver NAMES v5-cmake v5-cmake.exe PATHS "${tools}/bin" "${tools}/Scripts" NO_DEFAULT_PATH REQUIRED)
set(options)
if(HOST)
    list(APPEND options --host)
endif()
execute_process(COMMAND "${driver}" _check-library --prefix "${PREFIX}" --share "${CMAKE_CURRENT_LIST_DIR}"
    --cmake "${CMAKE_COMMAND}" ${options} -- ${LIBRARIES} COMMAND_ERROR_IS_FATAL ANY)
