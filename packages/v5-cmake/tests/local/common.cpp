#include <v5/assets.hpp>

#ifndef HAS_SETTINGS
#error "The local library needs the transitive compile definition"
#endif

unsigned first_byte() {
    return std::to_integer<unsigned>(v5::asset<"shared", "asset.txt">().front());
}
