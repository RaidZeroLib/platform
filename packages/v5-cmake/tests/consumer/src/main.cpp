#include "Sign/stamp/stamp.hpp"
#include "greeter/greeter.hpp"
// Found through greeter, which links punctuation PUBLIC with LIBRARIES
#include "punctuation/punctuation.hpp"
#include "team.hpp"

// The team's own settings reach its own sources
#if !defined(TEAM_DEFINITION) || !defined(TEAM_FLAG)
#error "The team's settings didn't reach its own sources"
#endif

static_assert(GREETER_STANDARD == 202002L);

// Uses each library and its asset, so linking fails if one is missing
int main() { return team + greeting()[0] + signature()[0] + stamp()[0]; }
