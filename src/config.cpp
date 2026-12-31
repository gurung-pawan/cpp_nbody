#include "config.hpp"

#include <charconv>
#include <optional>
#include <print>
#include <string_view>
#include <system_error>

namespace nbody {

bool parse_uint(std::string_view str, unsigned int& out) {
  auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), out);
  return ec == std::errc{} && ptr == str.data() + str.size();
}

bool parse_double(std::string_view str, double& out) {
  auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), out);
  return ec == std::errc{} && ptr == str.data() + str.size();
}

std::optional<config> args_to_config(int argc, char** argv) {
  nbody::config conf{};

  for (int i = 1; i < argc; ++i) {
    std::string_view arg = argv[i];

    if (arg == "--n" || arg == "--steps" || arg == "--dt" || arg == "--eps" ||
        arg == "--seed") {
      if (++i >= argc) {
        std::println(stderr, "nbody: {} requires a value", arg);
        return std::nullopt;
      }

      std::string_view value = argv[i];

      bool error = (arg == "--n" && !parse_uint(value, conf.N)) ||
                   (arg == "--steps" && !parse_uint(value, conf.steps)) ||
                   (arg == "--dt" && !parse_double(value, conf.dt)) ||
                   (arg == "--eps" && !parse_double(value, conf.eps)) ||
                   (arg == "--seed" && !parse_uint(value, conf.seed));

      if (error) {
        std::println(stderr, "nbody: invalid value passed {}", value);
        return std::nullopt;
      }
    } else if (arg == "--no-csv") {
      conf.write_to_file = false;
    } else if (arg == "--timed") {
      conf.timed = true;
    } else {
      std::println(stderr, "nbody: {}: unrecognized argument", arg);
      return std::nullopt;
    }
  }

  return conf;
}

}  // namespace nbody
