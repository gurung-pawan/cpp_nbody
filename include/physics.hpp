#pragma once

#include <vector>

#include "body.hpp"

namespace nbody {
void compute_acceleration(std::vector<body>& bodies, const double G,
                          const double eps);
}  // namespace nbody
