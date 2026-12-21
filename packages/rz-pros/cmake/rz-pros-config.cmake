include_guard(DIRECTORY)

find_package(v5-cmake REQUIRED)

if(NOT V5_TOOLCHAIN)
    message(FATAL_ERROR "rz-pros builds for V5 with its toolchain. Configure with `v5-cmake configure --mode v5`, or pass "
        "--toolchain \"$ENV{CONDA_PREFIX}/share/v5-toolchain/toolchain.cmake\".")
endif()

set(RZ_PROS_KERNEL_VERSION @KERNEL_VERSION@)
set(RZ_PROS_LVGL_VERSION @LVGL_VERSION@)

if(DEFINED ENV{XDG_CACHE_HOME})
    set(_cache "$ENV{XDG_CACHE_HOME}/rz")
elseif(CMAKE_HOST_WIN32)
    set(_cache "$ENV{LOCALAPPDATA}/rz")
else()
    set(_cache "$ENV{HOME}/.cache/rz")
endif()

# PROS templates contain VEX's SDK or have no license, so they are downloaded instead of packaged.
# Files are made read-only because editors open them when navigating into PROS headers.
function(_rz_pros_fetch name url sha256 out_dir)
    set(dir "${_cache}/pros/${name}")
    file(LOCK "${dir}.lock")
    if(NOT EXISTS "${dir}")
        message(STATUS "Downloading PROS ${name}")
        file(DOWNLOAD "${url}" "${dir}.zip" EXPECTED_HASH SHA256=${sha256})
        file(ARCHIVE_EXTRACT INPUT "${dir}.zip" DESTINATION "${dir}.tmp")
        file(CHMOD_RECURSE "${dir}.tmp"
            FILE_PERMISSIONS OWNER_READ GROUP_READ WORLD_READ
            DIRECTORY_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)
        file(RENAME "${dir}.tmp" "${dir}")
        file(REMOVE "${dir}.zip")
    endif()
    file(LOCK "${dir}.lock" RELEASE)
    set(${out_dir} "${dir}" PARENT_SCOPE)
endfunction()

_rz_pros_fetch(kernel@${RZ_PROS_KERNEL_VERSION}
    "https://github.com/purduesigbots/pros/releases/download/${RZ_PROS_KERNEL_VERSION}/kernel%40${RZ_PROS_KERNEL_VERSION}.zip"
    @KERNEL_SHA256@ RZ_PROS_KERNEL_DIR)
_rz_pros_fetch(liblvgl@${RZ_PROS_LVGL_VERSION}
    "https://pros.cs.purdue.edu/v5/_static/releases/liblvgl%40${RZ_PROS_LVGL_VERSION}.zip"
    @LVGL_SHA256@ RZ_PROS_LVGL_DIR)

set(_firmware "${RZ_PROS_KERNEL_DIR}/firmware")
add_library(pros::kernel INTERFACE IMPORTED)
v5_platform(pros::kernel)
target_include_directories(pros::kernel INTERFACE "${RZ_PROS_KERNEL_DIR}/include" "${RZ_PROS_LVGL_DIR}/include")
target_compile_definitions(pros::kernel INTERFACE
    _POSIX_THREADS _UNIX98_THREAD_MUTEX_ATTRIBUTES _POSIX_TIMERS _POSIX_MONOTONIC_CLOCK
    _PROS_INCLUDE_LIBLVGL_LLEMU_H _PROS_INCLUDE_LIBLVGL_LLEMU_HPP)
target_compile_options(pros::kernel INTERFACE
    -ffunction-sections -fdata-sections -funwind-tables $<$<COMPILE_LANGUAGE:C,CXX>:-Wno-psabi>)

# Use an angle include so CMake does not copy the timestamp of main.h to the generated PCH wrapper.
target_precompile_headers(pros::kernel INTERFACE
    "$<$<AND:$<COMPILE_LANGUAGE:CXX>,$<STREQUAL:$<TARGET_PROPERTY:TYPE>,EXECUTABLE>>:<${RZ_PROS_KERNEL_DIR}/include/main.h$<ANGLE-R>>")

# Leave room for small edits before the next function moves.
if(V5_TOOLCHAIN STREQUAL "v5-gcc")
    target_compile_options(pros::kernel INTERFACE $<$<COMPILE_LANGUAGE:C,CXX>:-fmin-function-alignment=64>)
endif()

# Keep the boot code first, then archives, then project objects. Align the data sections
# so small changes to one section don't shift every address that follows it.
set(_layout "${CMAKE_CURRENT_BINARY_DIR}/rz-pros.ld")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${_firmware}/v5-common.ld")
file(READ "${_firmware}/v5-common.ld" _script)
foreach(_section IN ITEMS .text .rodata .data .bss)
    string(REPLACE "*(${_section})" "*.a:*(${_section} SORT_BY_NAME(${_section}.*))\n   *(${_section})"
        _script "${_script}")
endforeach()
foreach(_section IN ITEMS .rodata .data ".bss (NOLOAD)")
    string(REPLACE "${_section} : {" "${_section} : ALIGN(8192) {" _script "${_script}")
endforeach()
file(CONFIGURE OUTPUT "${_layout}" CONTENT "${_script}" @ONLY)
set_property(TARGET pros::kernel APPEND PROPERTY INTERFACE_LINK_DEPENDS "${_firmware}/v5.ld" "${_layout}")

# PROS links its own libc and libm, so only libgcc and libstdc++ come from the toolchain
target_link_options(pros::kernel INTERFACE
    -nostdlib -funwind-tables
    "LINKER:-T,${_firmware}/v5.ld,-T,${_layout}"
    "LINKER:--gc-sections,--no-warn-rwx-segments,--sort-section=alignment,--sort-common")
# Preserve the PROS link order because it determines which weak definition the linker selects.
# Set this group as the standard libraries so CMake places it at the end of each link line.
# This lets the linker resolve references to libc and libm from all preceding libraries.
# PROS declares weak LCD references. Load LVGL's definitions before section garbage collection.
set(_libraries "-Wl,--start-group ${_firmware}/libc.a \
-Wl,--whole-archive ${RZ_PROS_LVGL_DIR}/firmware/liblvgl.a -Wl,--no-whole-archive \
${_firmware}/libm.a ${_firmware}/libpros.a -lgcc -lstdc++ -Wl,--end-group")
set(CMAKE_C_STANDARD_LIBRARIES "${_libraries}")
set(CMAKE_CXX_STANDARD_LIBRARIES "${_libraries}")
