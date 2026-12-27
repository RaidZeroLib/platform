#include <v5/assets.hpp>

#ifndef HAS_SETTINGS
#error "The local library needs the transitive compile definition"
#endif

static_assert(SHARED_VALUE == 42);
#ifdef __EXCEPTIONS
#error "The local library should compile without exceptions"
#endif

unsigned first_byte() {
    return std::to_integer<unsigned>(v5::asset<"shared", "asset.txt">().front());
}
