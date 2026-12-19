#include "{{name}}/{{name}}.hpp"
#include "pros/rtos.hpp"

namespace {{name}} {

double seconds() { return to_seconds(pros::millis()); }

}  // namespace {{name}}
