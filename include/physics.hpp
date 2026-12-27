#pragma once

#include <vector>

#include "body.hpp"

namespace nbody {
void compute_accelerations(std::vector<body>& bodies, const double G,
                          const double eps);

void step_verlet(std::vector<body>& bodies, const double dt, const double G, const double eps);
}  // namespace nbody
