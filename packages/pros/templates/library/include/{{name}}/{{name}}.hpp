#pragma once

namespace {{name}} {

constexpr double to_seconds(unsigned milliseconds) { return milliseconds / 1000.0; }

// Seconds since the program started
double seconds();

}  // namespace {{name}}
