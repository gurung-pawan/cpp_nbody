#include "physics.hpp"

#include <cmath>
#include <cstddef>
#include <vector>

#include "body.hpp"

namespace nbody {

void compute_accelerations(std::vector<body>& bodies, const double G,
                           const double eps) {
  for (std::size_t i = 0; i < bodies.size(); ++i) {
    auto& bi = bodies[i];
    bi.acc.to_zeros();
    for (std::size_t j = 0; j < bodies.size(); ++j) {
      if (i == j) continue;
      const auto& bj = bodies[j];
      const auto dpos = bj.pos - bi.pos;
      const auto dis_sq = dpos.norm_sq() + (eps * eps);
      const auto inv_d3 = 1.0 / (dis_sq * std::sqrt(dis_sq));
      bi.acc += G * bj.mass * inv_d3 * dpos;
    }
  }
}

void step_verlet(std::vector<body>& bodies, const double dt, const double G,
                 const double eps) {
  for (auto& body : bodies) {
    body.vel += 0.5 * dt * body.acc;
    body.pos += body.vel * dt;
  }

  compute_accelerations(bodies, G, eps);

  for (auto& body : bodies) body.vel += 0.5 * dt * body.acc;
}

double compute_kinetic_energy(const std::vector<body>& bodies) {
  double ke = 0.0;
  for (const auto& body : bodies) {
    ke += body.mass * body.vel.norm_sq();
  }
  ke *= 0.5;
  return ke;
}

double compute_potential_energy(const std::vector<body>& bodies, const double G,
                                const double eps) {
  double pe = 0.0;

  for (std::size_t i = 0; i < bodies.size(); ++i) {
    const auto& bi = bodies[i];
    for (std::size_t j = i + 1; j < bodies.size(); ++j) {
      const auto& bj = bodies[j];
      const auto dpos = bj.pos - bi.pos;
      const auto dis_sq = dpos.norm_sq() + (eps * eps);
      pe += (G * bi.mass * bj.mass) / std::sqrt(dis_sq);
    }
  }
  return -pe;
}

double compute_total_energy(const std::vector<body>& bodies, const double G,
                            const double eps) {
  const auto ke = compute_kinetic_energy(bodies);
  const auto pe = compute_potential_energy(bodies, G, eps);

  return ke + pe;
}

}  // namespace nbody
