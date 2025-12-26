#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"
#include "transSPH/core/parameters.hpp"

#include <vector>

namespace transSPH {
namespace physics {

// Forward declaration
class KernelFunctions;

/**
 * Computes virtual forces acting on traffic particles.
 *
 * External forces:
 *   f_ext = ρ(g - cu)  where g is acceleration field, c is damping
 *
 * Internal forces:
 *   f_p = -∇(kρ^γ)     pressure force
 *   f_v = ∇²(μu)       viscosity force
 */
class ForceCalculator {
public:
    ForceCalculator(const core::SimulationParameters& params,
                    const KernelFunctions& kernels);

    // Compute density at each particle using SPH interpolation
    void compute_density(std::vector<core::Particle>& particles,
                        const std::vector<std::vector<core::ParticleIndex>>& neighbors) const;

    // Compute pressure force f_p
    core::Vec2 compute_pressure_force(
        const core::Particle& particle_i,
        const std::vector<core::Particle>& particles,
        const std::vector<core::ParticleIndex>& neighbors) const;

    // Compute viscosity force f_v
    core::Vec2 compute_viscosity_force(
        const core::Particle& particle_i,
        const std::vector<core::Particle>& particles,
        const std::vector<core::ParticleIndex>& neighbors) const;

    // Compute external force (acceleration + damping)
    core::Vec2 compute_external_force(
        const core::Particle& particle,
        const core::Vec2& road_tangent) const;

    // Compute total acceleration for a particle
    core::Vec2 compute_acceleration(
        const core::Particle& particle_i,
        const std::vector<core::Particle>& particles,
        const std::vector<core::ParticleIndex>& neighbors,
        const core::Vec2& road_tangent) const;

private:
    const core::SimulationParameters& params_;
    const KernelFunctions& kernels_;
};

}  // namespace physics
}  // namespace transSPH
