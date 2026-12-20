#include "main.h"

void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(0, "Hello from v5::platform");
}
void disabled() {}
void competition_initialize() {}
void autonomous() {}
void opcontrol() {}
