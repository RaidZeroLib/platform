#include <cstdint>

#include <v5/sdk.h>

extern "C" std::uint32_t time_from_a();
extern "C" std::uint32_t time_from_b();

int main() { return static_cast<int>(time_from_a() + time_from_b() + vexSystemTimeGet()); }
