#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"
#include "transSPH/core/parameters.hpp"

#include <vector>

namespace transSPH {
namespace simulation {

/**
 * Manages the collection of SPH particles representing traffic flow.
 */
class ParticleSystem {
public:
    explicit ParticleSystem(size_t initial_capacity = 10000);

    // Particle management
    core::ParticleIndex add_particle(const core::Particle& particle);
    void remove_particle(core::ParticleIndex idx);
    void clear();

    // Access particles
    core::Particle& operator[](core::ParticleIndex idx);
    const core::Particle& operator[](core::ParticleIndex idx) const;

    std::vector<core::Particle>& particles() { return particles_; }
    const std::vector<core::Particle>& particles() const { return particles_; }

    size_t num_particles() const { return particles_.size(); }
    size_t num_active() const;

    // Bulk operations
    void update_positions(double dt);
    void update_velocities(double dt);

private:
    std::vector<core::Particle> particles_;
};

}  // namespace simulation
}  // namespace transSPH
