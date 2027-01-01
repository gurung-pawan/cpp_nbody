#include "quadtree.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <vector>

#include "body.hpp"

namespace nbody {

AABB compute_root_box(const std::vector<body>& bodies) {
  AABB box;

  if (bodies.empty()) {
    box.center = {0.0, 0.0};
    box.half_size = 1.0;
    return box;
  }

  double min_x{INFINITY}, max_x{-INFINITY}, min_y{INFINITY}, max_y{-INFINITY};

  for (const auto& body : bodies) {
    const auto& x = body.pos.x();
    const auto& y = body.pos.y();
    assert(std::isfinite(x) && std::isfinite(y));

    min_x = std::min(min_x, x);
    max_x = std::max(max_x, x);
    min_y = std::min(min_y, y);
    max_y = std::max(max_y, y);
  }

  box.center = {0.5 * (min_x + max_x), 0.5 * (min_y + max_y)};
  box.half_size = 0.5 * std::max(max_x - min_x, max_y - min_y) * 1.05 + 1e-6;
  return box;
}

}  // namespace nbody
