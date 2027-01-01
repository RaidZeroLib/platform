#include "../single_task.hpp"

extern "C" void __real_user_initialize();
extern "C" void __wrap_user_initialize() {
    watched = pros::c::task_get_current();
    __real_user_initialize();
    watched = nullptr;
    printf("PROFILE %lu\n", (unsigned long)count);
    for (unsigned i = 0; i < count; i++) {
        printf("%08lx%c", (unsigned long)samples[i], i % 8 == 7 ? '\n' : ' ');
        if (i % 64 == 63) {
            fflush(stdout);
            pros::delay(10);
        }
    }
    printf("\nDONE\n");
    fflush(stdout);
}
