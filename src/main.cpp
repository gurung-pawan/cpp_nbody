#include <cstddef>
#include <fstream>
#include <iomanip>
#include <optional>
#include <print>
#include <vector>

#include "body.hpp"
#include "config.hpp"
#include "math/rangen.hpp"
#include "physics.hpp"

// --- helpers
static double ranpos(const nbody::config& conf) {
  return math::random_double(conf.min_pos, conf.max_pos, conf.seed);
}
static double ranvel(const nbody::config& conf) {
  return math::random_double(conf.min_vel, conf.max_vel, conf.seed);
}

void create_bodies(std::vector<nbody::body>& bodies,
                   const nbody::config& conf) {
  for (std::size_t i = 0; i < conf.N; ++i) {
    bodies.push_back({{ranpos(conf), ranpos(conf)},
                      {ranvel(conf), ranvel(conf)},
                      {0.0, 0.0},
                      1.0});
  }
}

// write into `pos_file`: step, id(index), x, y
void write_pos(std::ofstream& file, std::vector<nbody::body>& bodies,
               std::size_t step) {
  for (std::size_t i = 0; i < bodies.size(); ++i)
    file << std::setprecision(12) << step << ',' << i << ',' << bodies[i].pos.x() << ','
         << bodies[i].pos.y() << '\n';
}

// write into `energy_file`: step, energy
void write_energy(std::ofstream& file, std::vector<nbody::body>& bodies,
                  std::size_t step, const nbody::config& conf) {
  auto energy = nbody::compute_total_energy(bodies, conf.G, conf.eps);
  file << std::setprecision(12) << step << ',' << energy << '\n';
}

void nbody_controller(const nbody::config& conf) {
  // creation of bodies
  std::vector<nbody::body> bodies;
  create_bodies(bodies, conf);
  nbody::compute_accelerations(bodies, conf.G, conf.eps);

  // open the files
  std::ofstream pos_file(conf.pos_file_path);
  std::ofstream energy_file(conf.energy_file_path);

  pos_file << "step,id,x,y\n";
  energy_file << "step,energy\n";

  // computation
  for (std::size_t i = 0; i < conf.steps; ++i) {
    if (i % 5 == 0 && conf.write_to_file) write_pos(pos_file, bodies, i);
    if (conf.write_to_file) write_energy(energy_file, bodies, i, conf);

    nbody::step_verlet(bodies, conf.dt, conf.G, conf.eps);
  }

  energy_file.close();
  if (conf.write_to_file) std::println("Written to file: {}", conf.energy_file_path.string());
  pos_file.close();
  if (conf.write_to_file) std::println("Written to file: {}", conf.pos_file_path.string());
}

int main(int argc, char** argv) {
  auto conf = nbody::args_to_config(argc, argv);
  if (!conf) return 1;

  if (conf->N < 2) {
    std::println(stderr, "n has to be 2 or more, passed value: {}", conf->N);
    return 1;
  }

  if (conf->steps < 1) {
    std::println(stderr, "steps has to be 1 or more, passed value: {}", conf->steps);
    return 1;
  }

  if (conf->dt <= 0) {
    std::println(stderr, "dt has to be greater than 0, passed value: {}", conf->steps);
    return 1;
  }

  std::println("\n=== Configuration ===");
  std::println("steps:\t{}\nG:\t{}\nN:\t{}\ndt:\t{}\neps:\t{}\nseed:\t{}", conf->steps, conf->G, conf->N, conf->dt, conf->eps, conf->seed);
  std::println("csv:\t{}", conf->write_to_file ? "yes": "no");
  std::println("\n=== Configuration ===");

  nbody_controller(*conf);
}
