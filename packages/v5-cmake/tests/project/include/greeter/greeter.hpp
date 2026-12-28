#pragma once

#include <string_view>

static_assert(char(-1) < 0, "greeter requires signed char");

const char* greeting();

// -Wundef warns about this, which a team's project doesn't see in a system header
#if GREETER_UNDEFINED
#endif

// assets/greeter/signature.txt, which ships with the library
std::string_view signature();
