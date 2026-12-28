#if __has_include(<pros/api.h>)
#error "Unselected PROS headers reached the program"
#endif

#include "Sign/stamp/stamp.hpp"
#include "greeter/greeter.hpp"

// The program picks up the higher standard of its transitive dependency
static_assert(__cplusplus == 202302L);

#if __has_embed("static/stamp.txt") == __STDC_EMBED_NOT_FOUND__
#error "The linked library should expose its selected asset"
#endif

constexpr char greeting_asset[] = {
#embed "static/greeting.txt"
};

int main() { return greeting()[0] + stamp()[0] + greeting_asset[0]; }
