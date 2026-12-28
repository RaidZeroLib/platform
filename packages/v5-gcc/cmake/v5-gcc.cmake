# Identify the installed V5 toolchain by its Pixi package name.
set(V5_TOOLCHAIN "v5-gcc")

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_CXX_COMPILER arm-none-eabi-g++)
set(CMAKE_ASM_COMPILER arm-none-eabi-gcc)

set(V5_FLAGS "-mcpu=cortex-a9 -mfpu=neon-fp16 -mfloat-abi=hard -mthumb -Os -g")
# Let the linker drop unused functions and data
string(APPEND V5_FLAGS " -ffunction-sections -fdata-sections")
# Keep unwind tables for backtraces
string(APPEND V5_FLAGS " -funwind-tables")
# Leave room for small edits before the next function moves, which keeps patch uploads small
string(APPEND V5_FLAGS " -fmin-function-alignment=64")
# Hide notes about argument passing that changed in older GCC versions
string(APPEND V5_FLAGS " -Wno-psabi")
set(CMAKE_C_FLAGS_INIT "${V5_FLAGS}")
set(CMAKE_CXX_FLAGS_INIT "${V5_FLAGS}")
set(CMAKE_ASM_FLAGS_INIT "${V5_FLAGS}")

# CMake checks the compilers by linking a test program, which needs the program's startup code and linker scripts
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
