#pragma once

#include <vector>

#include "body.hpp"

namespace nbody {
void compute_accelerations(std::vector<body>& bodies, double G, double eps);

void step_verlet(std::vector<body>& bodies, double dt, double G, double eps);

double compute_kinetic_energy(const std::vector<body>& bodies);
double compute_potential_energy(const std::vector<body>& bodies, double G,
                                double eps);

double compute_total_energy(const std::vector<body>& bodies, double G,
                            double eps);
}  // namespace nbody
