#ifndef HAS_SETTINGS
#error "The program needs the transitive compile definition"
#endif

#if defined(SHARED_VALUE) || !defined(__EXCEPTIONS)
#error "The local library's private settings leaked into the program"
#endif

unsigned first_byte();

int main() {
    return first_byte();
}
