#pragma once

#include <array>
#include <memory>
#include <vector>

#include "body.hpp"
#include "math/vec.hpp"

namespace nbody {

struct AABB {
  math::vec2d center{};
  double half_size{};
};

struct QuadNode {
  AABB box{};
  double total_mass{};
  math::vec2d com{};
  int body_idx{-1};
  std::array<std::unique_ptr<QuadNode>, 4> children{};
  bool is_leaf() const noexcept { return children[0] == nullptr; }
};

AABB compute_root_box(const std::vector<body>& bodies);

}  // namespace nbody
