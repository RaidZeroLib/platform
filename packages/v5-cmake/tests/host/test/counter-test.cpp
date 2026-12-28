#if __has_include(<unselected.hpp>)
#error "Unselected project headers reached the test"
#endif

#include "counter/counter.hpp"

#include <test/mocks/motor.hpp>

constexpr char other[] = {
#embed "counter/count.txt"
};
static_assert(other[0] != count_asset[0]);
static_assert(sizeof(count_asset) == 2 && count_asset[0] == '4' && count_asset[1] == '2');

int main() { return count() == MOCK_VALUE ? 0 : 1; }
