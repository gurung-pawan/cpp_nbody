#include "physics.hpp"

#include <cstddef>
#include <vector>

namespace nbody {
void compute_acceleration(std::vector<body>& bodies, const double G,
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
}  // namespace nbody
