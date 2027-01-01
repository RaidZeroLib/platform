#include <cstdio>

#include "main.h"
volatile uint32_t sink;
#include "RaidZeroLib/api/Pathing/CubicBezier.hpp"
void initialize() {
    pros::delay(500);
    rz::CubicBezier curve({au::meters(0), au::meters(0), au::degrees(0), au::meters(2)},
                          {au::meters(4), au::meters(2), au::degrees(0), au::meters(2)});
    auto runPath = [&] { sink = curve.toDiscrete(au::meters(0.02), true).size(); };
    runPath();

    auto t = pros::micros();
    for (int j = 0; j < 180; j++) runPath();
    printf("PATH %lu %lu\n", (unsigned long)sink, (unsigned long)(pros::micros() - t));
    fflush(stdout);
}
void competition_initialize() {}
void disabled() {}
void opcontrol() {
    for (unsigned j = 0;; j++) {
        auto start = pros::micros();
        while (pros::micros() - start < 2500) {
            sink = j;
        }
        printf("LOG %u\n", j);
        fflush(stdout);
        pros::delay(20);
    }
}
void autonomous() {}
