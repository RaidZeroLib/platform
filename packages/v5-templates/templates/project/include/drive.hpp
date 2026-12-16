#pragma once

// The power for each side of a tank drive, from -1 (full reverse) to 1 (full forward)
struct Sides {
    double left;
    double right;
};

// Arcade drive: mixes forward and turn, each from -1 to 1, into the power for each side. When the mix asks a side for
// more than full power, both sides scale down together, so the robot still turns the way the driver asked.
Sides arcade(double forward, double turn);
