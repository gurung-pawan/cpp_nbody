#pragma once

#include <array>
#include <cstddef>
#include <memory>
#include <vector>

#include "body.hpp"
#include "math/vec.hpp"

namespace nbody {

inline constexpr int SW = 0, SE = 1, NW = 2, NE = 3;

struct AABB {
  math::vec2d center;
  double half_size{};
};

struct QuadNode {
  AABB box{};
  double total_mass{};
  math::vec2d com;
  std::vector<std::size_t> indices;
  std::array<std::unique_ptr<QuadNode>, 4> children{};
  [[nodiscard]]
  bool is_leaf() const noexcept {
    return children[0] == nullptr;
  }

  QuadNode() = default;
  explicit QuadNode(AABB box) : box(box) {};
};

AABB compute_root_box(const std::vector<body>& bodies);

inline std::size_t quadrant_for(const AABB& box,
                                const math::vec2d& pos) noexcept {
  return (pos.x() >= box.center.x() ? 1 : 0) +
         (pos.y() >= box.center.y() ? 2 : 0);
}

void subdivide(QuadNode& node);
void insert(QuadNode& node, std::size_t body_idx,
            const std::vector<body>& bodies, int depth = 0);

}  // namespace nbody
