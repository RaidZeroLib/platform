#include "main.h"
#include "bearing/bearing.hpp"
#include <v5/assets.hpp>

// Runs once when the program starts, before any competition mode.
void initialize() {
    pros::lcd::initialize();
    pros::lcd::set_text(0, "Hello from bearing");
}

// Runs while the robot is disabled by field control.
void disabled() {}

// Runs after initialize() when connected to field control, e.g. to choose an autonomous routine.
void competition_initialize() {}

// Runs during the autonomous period.
void autonomous() {}

// Runs during driver control.
void opcontrol() { pros::lcd::print(1, "%.2f %zu", bearing::to(3.0, 4.0), v5::asset<"message.txt">().size()); }
