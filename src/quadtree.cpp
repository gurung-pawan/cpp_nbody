#include "quadtree.hpp"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <memory>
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

  constexpr double inf = std::numeric_limits<double>::infinity();
  double min_x{inf}, max_x{-inf};
  double min_y{inf}, max_y{-inf};

  for (const auto& body : bodies) {
    const double x = body.pos.x();
    const double y = body.pos.y();
    assert(std::isfinite(x) && std::isfinite(y));

    min_x = std::min(min_x, x);
    max_x = std::max(max_x, x);
    min_y = std::min(min_y, y);
    max_y = std::max(max_y, y);
  }

  box.center = {0.5 * (min_x + max_x), 0.5 * (min_y + max_y)};
  box.half_size = (0.5 * std::max(max_x - min_x, max_y - min_y) * 1.05) + 1e-6;
  return box;
}

void subdivide(QuadNode& node) {
  // NW(2) | NE(3)
  // ------0------
  // SW(0) | SE(1)
  const double h = 0.5 * node.box.half_size;
  const double cx = node.box.center.x();
  const double cy = node.box.center.y();

  for (std::size_t i = 0; i < 4; ++i) {
    const double x_sign = (i & 1U) != 0 ? 1.0 : -1.0;
    const double y_sign = (i & 2U) != 0 ? 1.0 : -1.0;
    node.children[i] = std::make_unique<QuadNode>(
        AABB{.center = {cx + (x_sign * h), cy + (y_sign * h)}, .half_size = h});
  }
}

void insert(QuadNode& node, std::size_t body_idx,
            const std::vector<body>& bodies, int depth) {
  if (node.is_leaf()) {
    if (node.indices.empty() || depth >= 32) {
      node.indices.push_back(body_idx);
      return;
    }

    std::size_t old_idx = node.indices[0];
    node.indices.clear();

    subdivide(node);

    std::size_t old_idx_quad = quadrant_for(node.box, bodies[old_idx].pos);
    insert(*node.children[old_idx_quad], old_idx, bodies, depth + 1);
  }

  std::size_t body_idx_quad = quadrant_for(node.box, bodies[body_idx].pos);

  insert(*node.children[body_idx_quad], body_idx, bodies, depth + 1);
}

}  // namespace nbody
