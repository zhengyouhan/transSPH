#pragma once

#include <cstdint>
#include <vector>

namespace transSPH {
namespace core {

// Forward declarations
struct Particle;
struct SimulationParameters;

// Type aliases
using ParticleIndex = int32_t;
using RoadIndex = int32_t;
using CellIndex = int32_t;

/**
 * 2D Vector for positions, velocities, forces, etc.
 */
struct Vec2 {
    double x = 0.0;
    double y = 0.0;

    Vec2() = default;
    Vec2(double x_, double y_) : x(x_), y(y_) {}
};

/**
 * Axis-aligned bounding box for spatial queries.
 */
struct AABB {
    Vec2 min;
    Vec2 max;
};

}  // namespace core
}  // namespace transSPH
