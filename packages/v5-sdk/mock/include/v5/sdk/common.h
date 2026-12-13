// What the other headers have in common. Tests decide what the functions do with <v5/mock/sdk.h>.
#pragma once

#ifdef __arm__
#error "This is the mock build of v5-sdk, which is for the host. Its v5 build is for V5"
#endif

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
