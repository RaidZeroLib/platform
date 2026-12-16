#include <v5/sdk.h>

// Not inlined either, so the check sees a call from C. It differs from time_from_a, so LTO keeps both
__attribute__((noinline)) uint32_t time_from_b(void) { return vexSystemTimeGet() + 1; }
