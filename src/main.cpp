#include <cstddef>
#include <filesystem>
#include <fstream>
#include <vector>

#include "body.hpp"
#include "math/rangen.hpp"
#include "physics.hpp"

// --- configuration
constexpr std::size_t steps = 5000, N = 50;
constexpr double dt = 0.001, G = 1.0, eps = 0.05;
constexpr double min_pos = -5.0, max_pos = 5.0;
constexpr double min_vel = -0.2, max_vel = 0.2;
constexpr unsigned int seed = 4;

std::filesystem::path pos_file_path = "positions.csv",
                      energy_file_path = "energy.csv";

// --- helpers
static double ranpos() { return math::random_double(min_pos, max_pos, seed); }
static double ranvel() { return math::random_double(min_vel, max_vel, seed); }

void create_bodies(std::vector<nbody::body>& bodies) {
  for (std::size_t i = 0; i < N; ++i) {
    bodies.push_back(
        {{ranpos(), ranpos()}, {ranvel(), ranvel()}, {0.0, 0.0}, 1.0});
  }
}

// write into `pos_file`: step, id(index), x, y
void write_pos(std::ofstream& file, std::vector<nbody::body>& bodies,
               std::size_t step) {
  for (std::size_t i = 0; i < bodies.size(); ++i)
    file << step << ',' << i << ',' << bodies[i].pos.x() << ','
         << bodies[i].pos.y() << '\n';
}

// write into `energy_file`: step, energy
void write_energy(std::ofstream& file, std::vector<nbody::body>& bodies,
                  std::size_t step) {
  auto energy = nbody::compute_total_energy(bodies, G, eps);
  file << step << ',' << energy << '\n';
}

int main() {
  // creation of bodies
  std::vector<nbody::body> bodies;
  create_bodies(bodies);
  nbody::compute_accelerations(bodies, G, eps);

  // open the files
  std::ofstream pos_file(pos_file_path);
  std::ofstream energy_file(energy_file_path);

  pos_file << "step,id,x,y\n";
  energy_file << "step,energy\n";

  // computation
  for (std::size_t i = 0; i < steps; ++i) {
    if (i % 5 == 0) write_pos(pos_file, bodies, i);
    write_energy(energy_file, bodies, i);

    nbody::step_verlet(bodies, dt, G, eps);
  }

  energy_file.close();
  pos_file.close();
}
