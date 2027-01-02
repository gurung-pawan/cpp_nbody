#pragma once

#include <array>
#include <memory>
#include <utility>
#include <vector>

#include "body.hpp"
#include "math/vec.hpp"

namespace nbody {

inline constexpr int SW = 0, SE = 1, NW = 2, NE = 3;

struct AABB {
  math::vec2d center{};
  double half_size{};
};

struct QuadNode {
  AABB box{};
  double total_mass{};
  math::vec2d com{};
  std::vector<int> indices{};
  std::array<std::unique_ptr<QuadNode>, 4> children{};
  bool is_leaf() const noexcept { return children[0] == nullptr; }

  QuadNode() = default;
  explicit QuadNode(AABB box) : box(std::move(box)) {};
};

AABB compute_root_box(const std::vector<body>& bodies);

inline int quadrant_for(const AABB& box, const math::vec2d& pos) noexcept {
  return (pos.x() >= box.center.x()) | ((pos.y() >= box.center.y()) << 1);
}

void subdivide(QuadNode& node);
void insert(QuadNode& node, int body_idx, const std::vector<body>& bodies,
            int depth = 0);

}  // namespace nbody
