#include "../single_task.hpp"

volatile uint32_t sink;
extern "C" __attribute__((noinline, noipa)) void phaseA() {
    uint32_t x = sink;
    for (int i = 0; i < 20000; i++) x = x * 1664525 + 1013904223;
    sink = x;
}
extern "C" __attribute__((noinline, noipa)) void phaseB() {
    uint32_t x = sink;
    for (int i = 0; i < 20000; i++) x = (x << 3) ^ (x >> 2) ^ i;
    sink = x;
}
void initialize() {
    pros::delay(500);
    watched = pros::c::task_get_current();
    auto start = pros::micros();
    while (pros::micros() - start < 300000) phaseA();
    pros::delay(100);
    while (pros::micros() - start < 1300000) phaseB();
    watched = nullptr;
    static uint32_t pcs[2048], hits[2048];
    unsigned n = 0;
    for (unsigned i = 0; i < count; i++) {
        unsigned j = 0;
        for (; j < n && pcs[j] != samples[i]; j++) {
        }
        if (j == n) pcs[n++] = samples[i];
        hits[j]++;
    }
    for (int run = 0; run < 3; run++) {
        printf("SAMPLE %lu %u\n", (unsigned long)count, n);
        for (unsigned i = 0; i < n; i++) printf("PC %08lx %lu\n", (unsigned long)pcs[i], (unsigned long)hits[i]);
        printf("DONE\n");
        fflush(stdout);
        pros::delay(500);
    }
}
void competition_initialize() {}
void disabled() {}
void opcontrol() {}
void autonomous() {}
