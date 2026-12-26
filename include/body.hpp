#pragma once

#include "math/vec.hpp"

namespace nbody {

  struct body {
    math::vec2d pos, vel, acc;
    double mass{1.0};
  };

} // namespace body
