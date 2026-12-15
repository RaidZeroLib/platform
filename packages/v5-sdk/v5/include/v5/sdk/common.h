// How the other headers call VEXos, which keeps a table of pointers to its functions at a fixed address. There is nothing
// to link.
#pragma once

#ifndef __arm__
#error "This v5-sdk calls VEXos, so it only builds for V5. Its mock build is for the host"
#endif

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

// generate_mock.py finds the functions by this, so each starts with it and has its result, name and parameters on one line.
// The program has one copy of each function, never inlined, so tools that redirect a function while the program runs,
// such as v5gdb with the serial functions, have one function to patch. C++ emits an inline function only where it's
// used, and the linker keeps one. C can't in a header, so each C file has a weak copy of every function, and
// v5-sdk-config.cmake adds -ffunction-sections and --gc-sections, so the linker keeps only the used ones, once.
#ifdef __cplusplus
#define V5_SDK_FUNCTION inline __attribute__((noinline))
#else
#define V5_SDK_FUNCTION __attribute__((weak, noinline))
#endif

#define V5_SDK_TABLE 0x037fc000u
// The function that the table points to at offset, with its result and parameter types
#define V5_SDK_CALL(offset, result, parameters) (**(result(*const *) parameters)(V5_SDK_TABLE + (offset)))
