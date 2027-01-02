#include <chrono>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iomanip>
#include <print>
#include <ratio>
#include <vector>

#include "body.hpp"
#include "config.hpp"
#include "debug.hpp"
#include "math/rangen.hpp"
#include "math/vec.hpp"
#include "physics.hpp"

using Config = nbody::config;
using Bodies = std::vector<nbody::body>;

static double ranpos(const Config& conf) {
  return math::random_double(conf.min_pos, conf.max_pos, conf.seed);
}
static double ranvel(const Config& conf) {
  return math::random_double(conf.min_vel, conf.max_vel, conf.seed);
}

void create_bodies(Bodies& bodies, const Config& conf) {
  bodies.clear();
  bodies.reserve(conf.N);

  for (std::size_t i = 0; i < conf.N; ++i) {
    bodies.emplace_back(math::vec2d{ranpos(conf), ranpos(conf)},
                        math::vec2d{ranvel(conf), ranvel(conf)},
                        math::vec2d{0.0, 0.0}, 1.0);
  }
}

// write into `pos_file`: step, id(index), x, y
void write_pos(std::ofstream& file, const Bodies& bodies, std::size_t step) {
  for (std::size_t i = 0; i < bodies.size(); ++i) {
    file << step << ',' << i << ',' << bodies[i].pos.x() << ','
         << bodies[i].pos.y() << '\n';
  }
}

// write into `energy_file`: step, energy
void write_energy(std::ofstream& file, const Bodies& bodies, std::size_t step,
                  const nbody::config& conf) {
  auto energy = nbody::compute_total_energy(bodies, conf.G, conf.eps);
  file << std::setprecision(12) << step << ',' << energy << '\n';
}

void controller(Bodies& bodies, const Config& conf) {
  nbody::compute_accelerations(bodies, conf.G, conf.eps);

  if (conf.write_to_file) {
    std::ofstream pos_file(conf.pos_file_path);
    std::ofstream energy_file(conf.energy_file_path);

    pos_file << std::setprecision(12) << "step,id,x,y\n";
    energy_file << std::setprecision(12) << "step,energy\n";

    for (std::size_t step = 0; step < conf.steps; ++step) {
      if (step % 5 == 0) write_pos(pos_file, bodies, step);
      write_energy(energy_file, bodies, step, conf);
      nbody::step_verlet(bodies, conf.dt, conf.G, conf.eps);
    }

    pos_file.close();
    energy_file.close();

    DEBUG_PRINTLN("Written to file: {} and {}", conf.pos_file_path.string(),
                  conf.energy_file_path.string());
  } else {
    for (std::size_t i = 0; i < conf.steps; ++i) {
      nbody::step_verlet(bodies, conf.dt, conf.G, conf.eps);
    }
  }
}

int run(int argc, char** argv) {
  auto opt_conf = nbody::args_to_config(argc, argv);
  if (!opt_conf) return EXIT_FAILURE;
  auto& conf = *opt_conf;

  if (conf.N < 2 || conf.steps < 1 || conf.dt <= 0) {
    std::println(stderr, "Requirement: n > 1, steps > 0, dt > 0");
    return EXIT_FAILURE;
  }

  /// --- Debug Configuration
  DEBUG_PRINTLN("Set Configuration: ");
  DEBUG_PRINTLN("Steps:\t{}", conf.steps);
  DEBUG_PRINTLN("N:\t{}", conf.N);
  DEBUG_PRINTLN("G:\t{}", conf.G);
  DEBUG_PRINTLN("dt:\t{}", conf.dt);
  DEBUG_PRINTLN("eps:\t{}", conf.eps);
  DEBUG_PRINTLN("seed:\t{}", conf.seed);
  DEBUG_PRINTLN("csv:\t{}", conf.write_to_file ? "yes" : "no");
  /// --- Debug Configuration

  Bodies bodies;
  create_bodies(bodies, conf);

  const auto t0 = std::chrono::steady_clock::now();
  controller(bodies, conf);
  const auto t1 = std::chrono::steady_clock::now();

  const double total_ms =
      std::chrono::duration<double, std::milli>(t1 - t0).count();
  const double ms_per_step = total_ms / static_cast<double>(conf.steps);
  const double final_energy =
      nbody::compute_total_energy(bodies, conf.G, conf.eps);

  if (conf.timed) {
    std::println(
        "n={},steps={},total_ms={:.4f},ms_per_step={:.6f},final_energy={:.12f}",
        conf.N, conf.steps, total_ms, ms_per_step, final_energy);
  }
  return EXIT_SUCCESS;
}

int main(int argc, char** argv) {
  try {
    return run(argc, argv);
  } catch (const std::exception& e) {
    std::fputs(e.what(), stderr);
    std::fputs("\n", stderr);
  } catch (...) {
    std::fputs("unknown error\n", stderr);
  }
  return EXIT_FAILURE;
}
