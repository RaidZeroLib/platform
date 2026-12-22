#if __has_include(<pros/api.h>)
#error "Unselected PROS headers reached the program"
#endif
#include "Sign/stamp/stamp.hpp"
#include "greeter/greeter.hpp"

#include <v5/assets.hpp>

// The program picks up the higher standard of its transitive dependency
static_assert(__cplusplus == 202302L);

// Uses each library and the asset, so linking fails if one is missing
int main() {
    auto greeting_asset = v5::asset<"greeting.txt">();
    return greeting()[0] + stamp()[0] + static_cast<int>(greeting_asset[0]) + static_cast<int>(greeting_asset.size());
}
