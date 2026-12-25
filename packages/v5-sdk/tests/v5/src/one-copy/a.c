#include <v5/sdk.h>

// Not inlined either, so the check sees a call from C
__attribute__((noinline)) uint32_t time_from_a(void) { return vexSystemTimeGet(); }
