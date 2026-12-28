#ifndef HAS_SETTINGS
#error "The local library needs the transitive compile definition"
#endif

static_assert(SHARED_VALUE == 42);
#ifdef __EXCEPTIONS
#error "The local library should compile without exceptions"
#endif

constexpr unsigned char data[] = {
#embed "asset.txt"
};

unsigned first_byte() { return data[0]; }
