#include "transSPH/simulation/particle_system.hpp"

namespace transSPH {
namespace simulation {

ParticleSystem::ParticleSystem(size_t initial_capacity) {
    particles_.reserve(initial_capacity);
}

core::ParticleIndex ParticleSystem::add_particle(const core::Particle& particle) {
    // TODO: Add particle and return index
    return -1;
}

void ParticleSystem::remove_particle(core::ParticleIndex idx) {
    // TODO: Mark particle as inactive
}

void ParticleSystem::clear() {
    // TODO: Clear all particles
}

core::Particle& ParticleSystem::operator[](core::ParticleIndex idx) {
    return particles_[idx];
}

const core::Particle& ParticleSystem::operator[](core::ParticleIndex idx) const {
    return particles_[idx];
}

size_t ParticleSystem::num_active() const {
    // TODO: Count active particles
    return 0;
}

void ParticleSystem::update_positions(double dt) {
    // TODO: Update x += v * dt for all particles
}

void ParticleSystem::update_velocities(double dt) {
    // TODO: Update v += a * dt for all particles
}

}  // namespace simulation
}  // namespace transSPH
