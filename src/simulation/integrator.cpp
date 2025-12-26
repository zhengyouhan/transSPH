#include "transSPH/simulation/integrator.hpp"

namespace transSPH {
namespace simulation {

void EulerIntegrator::step(std::vector<core::Particle>& particles, double dt) {
    // TODO: Implement explicit Euler
    // x_new = x + v * dt
    // v_new = v + a * dt
}

void SymplecticEulerIntegrator::step(std::vector<core::Particle>& particles, double dt) {
    // TODO: Implement symplectic Euler
    // v_new = v + a * dt
    // x_new = x + v_new * dt
}

void LeapfrogIntegrator::step(std::vector<core::Particle>& particles, double dt) {
    // TODO: Implement leapfrog/Verlet integration
}

}  // namespace simulation
}  // namespace transSPH
