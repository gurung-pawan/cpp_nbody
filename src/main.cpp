#include <cstddef>
#include <print>
#include <vector>

#include "body.hpp"
#include "physics.hpp"

// temporary
void create_bodies(std::vector<nbody::body>& bodies) {
  bodies.push_back({{-1.0, 0.0}, {0.0, -0.5}, {}, 1.0});
  bodies.push_back({{1.0, 0.0}, {0.0, 0.5}, {}, 1.0});
}

void print_bodies(std::vector<nbody::body>& bodies) {
  for (std::size_t i = 0; i < bodies.size(); ++i) {
    const auto& body = bodies[i];
    std::println("Body {}: ", i);
    std::println("\tPosition: <{}, {}>", body.pos.x(), body.pos.y());
    std::println("\tVelocity: <{}, {}>", body.vel.x(), body.vel.y());
    std::println("\tAcceleration: <{}, {}>", body.acc.x(), body.acc.y());
    std::println("\tMass: {}\n", body.mass);
  }
}

std::size_t steps = 12566;
double dt = 0.001, G = 1.0, eps = 0.0;

int main() {
  std::vector<nbody::body> bodies;
  create_bodies(bodies);
  print_bodies(bodies);

  nbody::compute_accelerations(bodies, G, eps);

  for (std::size_t i = 0; i < steps; ++i) {
    if (i % 1000 == 0) {
      std::println("Step: {}", i);
      print_bodies(bodies);
    }

    nbody::step_verlet(bodies, dt, G, eps);
  }

  std::println("Step: {}", steps);
  print_bodies(bodies);

  return 0;
}
