#pragma once

#include <chrono>
#include <exception>
#include <optional>
#include <random>

namespace math {

inline std::mt19937 create_engine(std::optional<unsigned int> seed) {
  if (seed) return std::mt19937(*seed);
  try {
    std::random_device rd;
    return std::mt19937(rd());
  } catch (const std::exception&) {
    auto fallback_seed = static_cast<unsigned>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    return std::mt19937(fallback_seed);
  }
}

inline double random_double(double min, double max,
                            std::optional<unsigned int> seed = std::nullopt) {
  static auto gen = create_engine(seed);
  std::uniform_real_distribution<double> dist(min, max);
  return dist(gen);
}
}  // namespace math
