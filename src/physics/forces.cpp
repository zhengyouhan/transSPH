#include "transSPH/physics/forces.hpp"
#include "transSPH/physics/kernels.hpp"

namespace transSPH {
namespace physics {

ForceCalculator::ForceCalculator(const core::SimulationParameters& params,
                                 const KernelFunctions& kernels)
    : params_(params), kernels_(kernels) {
}

void ForceCalculator::compute_density(
    std::vector<core::Particle>& particles,
    const std::vector<std::vector<core::ParticleIndex>>& neighbors) const {
    // TODO: Implement ρ_i = Σ_j m_j * W_poly6(r_j - r_i, h)
}

core::Vec2 ForceCalculator::compute_pressure_force(
    const core::Particle& particle_i,
    const std::vector<core::Particle>& particles,
    const std::vector<core::ParticleIndex>& neighbors) const {
    // TODO: Implement f_p = -k * Σ_j (ρ_i^γ + ρ_j^γ)/2 * (m_j/ρ_j) * ∇W_spiky
    return {};
}

core::Vec2 ForceCalculator::compute_viscosity_force(
    const core::Particle& particle_i,
    const std::vector<core::Particle>& particles,
    const std::vector<core::ParticleIndex>& neighbors) const {
    // TODO: Implement f_v = μ * Σ_j (u_j - u_i) * (m_j/ρ_j) * ∇²W_viscosity
    return {};
}

core::Vec2 ForceCalculator::compute_external_force(
    const core::Particle& particle,
    const core::Vec2& road_tangent) const {
    // TODO: Implement f_ext = ρ * (g - c*u)
    return {};
}

core::Vec2 ForceCalculator::compute_acceleration(
    const core::Particle& particle_i,
    const std::vector<core::Particle>& particles,
    const std::vector<core::ParticleIndex>& neighbors,
    const core::Vec2& road_tangent) const {
    // TODO: Combine all forces and compute acceleration
    return {};
}

}  // namespace physics
}  // namespace transSPH
