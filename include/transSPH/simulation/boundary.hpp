#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"
#include "transSPH/geometry/road.hpp"

#include <vector>

namespace transSPH {
namespace simulation {

/**
 * Handles boundary conditions for particles.
 *
 * Uses project-and-reflect method: particles leaving the roadway
 * are projected back onto the boundary.
 */
class BoundaryHandler {
public:
    explicit BoundaryHandler(const geometry::RoadNetwork& road_network);

    // Apply boundary conditions to all particles
    void apply(std::vector<core::Particle>& particles) const;

    // Check if a particle is outside boundaries
    bool is_outside(const core::Particle& particle) const;

    // Project particle back onto road boundary
    void project_to_boundary(core::Particle& particle) const;

private:
    const geometry::RoadNetwork& road_network_;
};

/**
 * Generates particles at inflow boundaries based on traffic flow rate.
 */
class ParticleGenerator {
public:
    struct InflowCondition {
        core::RoadIndex road_id;
        double flow_rate;           // vehicles per hour
        double initial_velocity;    // initial speed
        double lateral_spread;      // spread across lanes
    };

    ParticleGenerator(double particle_mass, double particles_per_vehicle = 10.0);

    // Set inflow condition for a road
    void set_inflow(const InflowCondition& condition);

    // Generate particles for current time step
    std::vector<core::Particle> generate(double dt, double current_time);

private:
    double particle_mass_;
    double particles_per_vehicle_;
    std::vector<InflowCondition> inflows_;
    double accumulated_time_ = 0.0;
};

}  // namespace simulation
}  // namespace transSPH
