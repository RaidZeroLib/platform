#pragma once

#include <string_view>

const char* greeting();

// -Wundef warns about this, which a team's project doesn't see in a system header
#if GREETER_UNDEFINED
#endif

// static/greeter/signature.txt, which ships with the library
std::string_view signature();
