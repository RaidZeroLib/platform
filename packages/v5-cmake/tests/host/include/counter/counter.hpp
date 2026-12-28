#pragma once

#include <public/value.hpp>

inline int count() { return COUNT_VALUE; }

inline constexpr unsigned char count_asset[] = {
#embed "assets/counter/count.txt"
};
