#if __has_include(<unselected.hpp>)
#error "Unselected project headers reached the test"
#endif

#include <test/mocks/motor.hpp>
#include "counter/counter.hpp"

#include <cstdint>
#include <string_view>
#include <v5/assets.hpp>

// The library's asset, built with the host's compiler, and aligned for reading as wider types
int main() {
    auto asset = v5::asset<"counter", "count.txt">();
    std::string_view text{reinterpret_cast<const char*>(asset.data()), asset.size()};
    bool aligned = reinterpret_cast<std::uintptr_t>(asset.data()) % 16 == 0;
    return count() == MOCK_VALUE && text == "42" && aligned ? 0 : 1;
}
