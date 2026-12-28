#include "Sign/stamp/stamp.hpp"

#if __has_embed("static/greeting.txt")
#error "Unselected assets must stay outside the search path"
#endif

std::string_view stamp() {
    static constexpr char data[] = {
#embed "static/stamp.txt"
    };
    return {data, sizeof(data)};
}
