#include "main.h"

// Runs once when the program starts, before any competition mode.
void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(0, "Hello from {{name}}");
}

// Runs while the robot is disabled by field control.
void disabled() {}

// Runs after initialize() when connected to field control, e.g. to choose an autonomous routine.
void competition_initialize() {}

// Runs during the autonomous period.
void autonomous() {}

// Runs during driver control.
void opcontrol() {}
