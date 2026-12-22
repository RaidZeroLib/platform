#if __has_include(<greeter/robot/autonomous.hpp>) || __has_include(<pros/api.h>)
#error "Unselected project headers reached the library"
#endif
#include "greeter/greeter.hpp"
#include "punctuation/punctuation.hpp"

#include <v5/assets.hpp>

#include "detail.hpp"

// The library compiles with its own standard, C++20, where v5::asset works too
static_assert(__cplusplus == GREETER_STANDARD);
static_assert(greeter_detail == 1);

// A team's settings stay in the team's own code: its definitions, flags and include folders, and its -Wundef -Werror,
// which would stop on the second #if
#if defined(TEAM_DEFINITION) || defined(TEAM_FLAG) || __has_include("team.hpp")
#error "A team's settings reached greeter"
#endif
#if GREETER_UNDEFINED
#endif

const char* greeting() { return GREETING EXCLAMATION; }

std::string_view signature() {
    auto asset = v5::asset<"greeter", "signature.txt">();
    return {reinterpret_cast<const char*>(asset.data()), asset.size()};
}
