#pragma once

#include <filesystem>
#include <optional>
#include <string_view>

namespace nbody {

using sfp = std::filesystem::path;

struct config {
  unsigned int steps = 5000, N = 50;
  double dt = 0.001, G = 1.0, eps = 0.05;
  unsigned int seed = 42;
  bool write_to_file = true;
  bool timed = false;

  double min_pos = -5.0, max_pos = 5.0;
  double min_vel = -0.2, max_vel = 0.2;

  sfp pos_file_path = sfp("data") / "positions.csv",
                        energy_file_path = sfp("data") / "energy.csv";
};

bool parse_uint(std::string_view str, unsigned int& out);
bool parse_double(std::string_view, double& out);

std::optional<config> args_to_config(int argc, char** argv);

}  // namespace nbody
