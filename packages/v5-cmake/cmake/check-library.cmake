# Checks that each library installed in PREFIX builds in a project of its own, as in a team's: its file finds what it
# uses, its sources compile, and each header compiles alone at the library's oldest C++ standard. A recipe's test:
#
#   cmake -DPREFIX="$PREFIX" [-DHOST=ON] [-DLIBRARIES=<names>] -P "$PREFIX/share/v5-cmake/check-library.cmake"
#
# HOST=ON also builds with the host's compiler. LIBRARIES checks only the libraries named, not their dependencies too.
cmake_minimum_required(VERSION 4.0)

if(NOT PREFIX)
    message(FATAL_ERROR "check-library.cmake needs -DPREFIX=<the prefix the libraries are installed in>.")
endif()
cmake_path(ABSOLUTE_PATH PREFIX NORMALIZE)

file(GLOB configs "${PREFIX}/share/cmake/*/*Config.cmake")
set(libraries "")
foreach(config IN LISTS configs)
    cmake_path(GET config PARENT_PATH directory)
    cmake_path(GET directory FILENAME name)
    if(EXISTS "${PREFIX}/share/${name}/CMakeLists.txt")
        list(APPEND libraries ${name})
    endif()
endforeach()

if(LIBRARIES)
    foreach(library IN LISTS LIBRARIES)
        if(NOT library IN_LIST libraries)
            message(FATAL_ERROR "check-library.cmake found no library ${library} from v5_library in ${PREFIX}.")
        endif()
    endforeach()
    set(libraries ${LIBRARIES})
elseif(NOT libraries)
    message(FATAL_ERROR "check-library.cmake found no libraries from v5_library in ${PREFIX}.")
endif()

set(targets V5)
if(HOST)
    list(APPEND targets host)
endif()

# A build per library, so a dependency another library finds can't hide one this library's file doesn't
foreach(library IN LISTS libraries)
    foreach(target IN LISTS targets)
        message(STATUS "Checking ${library} on ${target}")
        set(build "${CMAKE_CURRENT_BINARY_DIR}/v5-check/${library}/${target}")
        # Not -DPREFIX: CMake can't identify the compiler with a PREFIX variable set
        set(arguments -S "${CMAKE_CURRENT_LIST_DIR}/check-library" -B "${build}" -G Ninja
            "-DCMAKE_PREFIX_PATH=${PREFIX}" "-DV5_CHECK_PREFIX=${PREFIX}" "-DLIBRARY=${library}")
        if(target STREQUAL "V5")
            list(APPEND arguments --toolchain "${CMAKE_CURRENT_LIST_DIR}/../v5-toolchain/toolchain.cmake")
        endif()

        execute_process(COMMAND "${CMAKE_COMMAND}" --fresh ${arguments} RESULT_VARIABLE failed)
        if(NOT failed)
            execute_process(COMMAND "${CMAKE_COMMAND}" --build "${build}" RESULT_VARIABLE failed)
        endif()
        if(failed)
            message(FATAL_ERROR "${library} doesn't build on ${target} in a project of its own, as it would in a "
                "team's: see above.")
        endif()
    endforeach()
endforeach()
message(STATUS "Checked ${libraries}")
