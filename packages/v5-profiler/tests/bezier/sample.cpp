#include "../single_task.hpp"

volatile uint32_t sink;
#include "RaidZeroLib/api/Pathing/CubicBezier.hpp"
void initialize() {
    pros::delay(500);
    rz::CubicBezier curve({au::meters(0), au::meters(0), au::degrees(0), au::meters(2)},
                          {au::meters(4), au::meters(2), au::degrees(0), au::meters(2)});
    auto runPath = [&] { sink = curve.toDiscrete(au::meters(0.02), true).size(); };
    runPath();
    auto self = pros::c::task_get_current();
    unsigned loops = 0;
    auto start = pros::micros();
    do {
        runPath();
        loops++;
    } while (pros::micros() - start < 120000);
    unsigned elapsed[12];
    for (int i = 0; i < 12; i++) {
        watched = (i % 4 == 1 || i % 4 == 2) ? self : nullptr;
        auto t = pros::micros();
        for (unsigned j = 0; j < loops; j++) runPath();
        elapsed[i] = pros::micros() - t;
        watched = nullptr;
    }
    printf("PATH %u %lu\n", loops, (unsigned long)sink);
    for (int i = 0; i < 12; i++) printf("TIME %d %u\n", i, elapsed[i]);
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
