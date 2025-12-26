#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"

#include <vector>

namespace transSPH {
namespace simulation {

/**
 * Time integration schemes for particle dynamics.
 */
class TimeIntegrator {
public:
    virtual ~TimeIntegrator() = default;

    // Integrate particle positions and velocities by one time step
    virtual void step(std::vector<core::Particle>& particles, double dt) = 0;
};

/**
 * Simple explicit Euler integration.
 */
class EulerIntegrator : public TimeIntegrator {
public:
    void step(std::vector<core::Particle>& particles, double dt) override;
};

/**
 * Symplectic Euler (semi-implicit) integration.
 * More stable for oscillatory systems.
 */
class SymplecticEulerIntegrator : public TimeIntegrator {
public:
    void step(std::vector<core::Particle>& particles, double dt) override;
};

/**
 * Leapfrog (Verlet) integration.
 * Second-order accurate, energy-conserving.
 */
class LeapfrogIntegrator : public TimeIntegrator {
public:
    void step(std::vector<core::Particle>& particles, double dt) override;
};

}  // namespace simulation
}  // namespace transSPH
