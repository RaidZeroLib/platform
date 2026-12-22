#include "bearing/bearing.hpp"
#include <cmath>

namespace bearing {

double to(double x, double y) { return std::atan2(y, x); }

}  // namespace bearing
