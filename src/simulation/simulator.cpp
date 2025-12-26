#include "transSPH/simulation/simulator.hpp"
#include "transSPH/simulation/integrator.hpp"
#include "transSPH/simulation/boundary.hpp"

namespace transSPH {
namespace simulation {

Simulator::Simulator(const core::SimulationParameters& params,
                     const geometry::RoadNetwork& road_network)
    : params_(params)
    , road_network_(road_network)
    , spatial_hash_(params.support_radius)
    , kernels_(params.support_radius)
    , force_calculator_(params, kernels_) {
}

Simulator::~Simulator() = default;

void Simulator::initialize() {
    // TODO: Initialize simulation state
}

void Simulator::step() {
    // TODO: Advance simulation by one time step
    // 1. Update spatial hash
    // 2. Find neighbors
    // 3. Compute density
    // 4. Compute forces
    // 5. Integrate
    // 6. Apply boundary conditions
    // 7. Generate new particles at inflows
}

void Simulator::step_n(int n) {
    for (int i = 0; i < n; ++i) {
        step();
    }
}

void Simulator::run_until(double time) {
    while (current_time_ < time) {
        step();
    }
}

void Simulator::set_integrator(std::unique_ptr<TimeIntegrator> integrator) {
    integrator_ = std::move(integrator);
}

void Simulator::set_generator(std::unique_ptr<ParticleGenerator> generator) {
    generator_ = std::move(generator);
}

double Simulator::get_density_at(const core::Vec2& position) const {
    // TODO: Interpolate density at arbitrary position using SPH
    return 0.0;
}

core::Vec2 Simulator::get_velocity_at(const core::Vec2& position) const {
    // TODO: Interpolate velocity at arbitrary position using SPH
    return {};
}

Simulator::Statistics Simulator::compute_statistics() const {
    // TODO: Compute mean/max density, velocity, etc.
    return {};
}

void Simulator::compute_forces() {
    // TODO: Compute forces for all particles
}

void Simulator::update_spatial_hash() {
    // TODO: Rebuild spatial hash grid
}

}  // namespace simulation
}  // namespace transSPH
