cmake_minimum_required(VERSION 4.0)
project(v5-sdk-tests C CXX)

find_package(v5-sdk REQUIRED)
set(CMAKE_NO_SYSTEM_FROM_IMPORTED ON)
add_compile_options(-Wall -Wextra -Werror)
add_link_options(--specs=nosys.specs)

foreach(standard 11 17 23)
    add_library(c${standard} OBJECT src/layout.c)
    set_target_properties(c${standard} PROPERTIES C_STANDARD ${standard} C_STANDARD_REQUIRED ON)
    target_link_libraries(c${standard} PRIVATE v5::sdk)
endforeach()

foreach(standard 17 20 23 26)
    add_executable(cxx${standard} src/main.cpp src/layout.c)
    set_target_properties(cxx${standard} PROPERTIES CXX_STANDARD ${standard} CXX_STANDARD_REQUIRED ON)
    target_link_libraries(cxx${standard} PRIVATE v5::sdk)
endforeach()

get_target_property(include v5::sdk INTERFACE_INCLUDE_DIRECTORIES)
file(GLOB headers RELATIVE "${include}" "${include}/v5/sdk/*.h")
foreach(header ${headers})
    file(CONFIGURE OUTPUT ${header}.c CONTENT "#include <${header}>\n")
    file(CONFIGURE OUTPUT ${header}.cpp CONTENT "#include <${header}>\n")
    list(APPEND sources ${CMAKE_CURRENT_BINARY_DIR}/${header}.c ${CMAKE_CURRENT_BINARY_DIR}/${header}.cpp)
endforeach()
add_library(self-contained OBJECT ${sources})
target_link_libraries(self-contained PRIVATE v5::sdk)

# One copy of each function that every call goes to, with and without LTO
foreach(lto OFF ON)
    add_executable(one-copy-lto-${lto} src/one-copy/a.c src/one-copy/b.c src/one-copy/main.cpp)
    set_target_properties(one-copy-lto-${lto} PROPERTIES INTERPROCEDURAL_OPTIMIZATION ${lto})
    target_link_libraries(one-copy-lto-${lto} PRIVATE v5::sdk)
    add_custom_command(TARGET one-copy-lto-${lto} POST_BUILD
        COMMAND "${CMAKE_COMMAND}" -DNM=${CMAKE_NM} -DOBJDUMP=${CMAKE_OBJDUMP} -DPROGRAM=$<TARGET_FILE:one-copy-lto-${lto}>
            -P "${CMAKE_CURRENT_SOURCE_DIR}/one-copy.cmake")
endforeach()
