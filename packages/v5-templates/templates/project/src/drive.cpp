#include "drive.hpp"

#include <algorithm>
#include <cmath>

Sides arcade(double forward, double turn) {
    double left = forward + turn;
    double right = forward - turn;
    double largest = std::max({std::abs(left), std::abs(right), 1.0});
    return {left / largest, right / largest};
}
