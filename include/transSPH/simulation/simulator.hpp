#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/parameters.hpp"
#include "transSPH/simulation/particle_system.hpp"
#include "transSPH/geometry/road.hpp"
#include "transSPH/geometry/spatial_hash.hpp"
#include "transSPH/physics/kernels.hpp"
#include "transSPH/physics/forces.hpp"

#include <memory>

namespace transSPH {
namespace simulation {

// Forward declarations
class TimeIntegrator;
class BoundaryHandler;
class ParticleGenerator;

/**
 * Main traffic simulation engine.
 *
 * Orchestrates SPH-based traffic simulation including:
 * - Particle management
 * - Force computation
 * - Time integration
 * - Boundary handling
 */
class Simulator {
public:
    Simulator(const core::SimulationParameters& params,
              const geometry::RoadNetwork& road_network);

    ~Simulator();

    // Simulation control
    void initialize();
    void step();                    // Advance by one time step
    void step_n(int n);             // Advance by n time steps
    void run_until(double time);    // Run until simulation time reaches target

    // State access
    double current_time() const { return current_time_; }
    const ParticleSystem& particles() const { return particles_; }
    ParticleSystem& particles() { return particles_; }

    // Configuration
    void set_integrator(std::unique_ptr<TimeIntegrator> integrator);
    void set_generator(std::unique_ptr<ParticleGenerator> generator);

    // Query functions
    double get_density_at(const core::Vec2& position) const;
    core::Vec2 get_velocity_at(const core::Vec2& position) const;

    // Statistics
    struct Statistics {
        double mean_density;
        double mean_velocity;
        double max_density;
        double min_velocity;
        size_t num_particles;
    };

    Statistics compute_statistics() const;

private:
    void compute_forces();
    void update_spatial_hash();

    core::SimulationParameters params_;
    const geometry::RoadNetwork& road_network_;

    ParticleSystem particles_;
    geometry::SpatialHashGrid spatial_hash_;

    physics::KernelFunctions kernels_;
    physics::ForceCalculator force_calculator_;

    std::unique_ptr<TimeIntegrator> integrator_;
    std::unique_ptr<BoundaryHandler> boundary_handler_;
    std::unique_ptr<ParticleGenerator> generator_;

    double current_time_ = 0.0;
    std::vector<std::vector<core::ParticleIndex>> neighbor_lists_;
};

}  // namespace simulation
}  // namespace transSPH
