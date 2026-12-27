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

int main() {
  std::vector<nbody::body> bodies;
  create_bodies(bodies);

  print_bodies(bodies);

  nbody::compute_acceleration(bodies, 1.0, 0.0);

  print_bodies(bodies);

  return 0;
}
