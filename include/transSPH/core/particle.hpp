#pragma once

#include <cstdint>

namespace transSPH {
namespace core {

/**
 * Represents a single SPH particle in the traffic simulation.
 * Each particle represents a small volume of traffic flow.
 */
struct Particle {
    double x, y;           // Position coordinates
    double vx, vy;         // Velocity components
    double ax, ay;         // Acceleration components
    double density;        // Local traffic density
    double mass;           // Virtual mass (related to traffic volume)
    int32_t road_id;       // ID of the road segment
    int32_t cell_id;       // ID of the current cell (for spatial hashing)
    bool active;           // Whether particle is in simulation
};

}  // namespace core
}  // namespace transSPH
