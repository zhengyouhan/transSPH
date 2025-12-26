#pragma once

namespace transSPH {
namespace core {

/**
 * Simulation parameters for the SPH traffic model.
 * Default values from the paper (Table I).
 */
struct SimulationParameters {
    // Time integration
    double dt = 0.025;              // Time step (seconds)

    // SPH parameters
    double support_radius = 52.0;   // Support radius h (feet)
    double particle_mass = 40.0;    // Virtual particle mass

    // Force coefficients
    double pressure_k = 6.0;        // Pressure coefficient k
    double pressure_gamma = 2.0;    // Pressure exponent γ (Greenshields: 2.0)
    double viscosity_mu = 1.0e4;    // Viscosity coefficient μ

    // External forces
    double external_accel = 60.0;   // External acceleration g
    double damping_factor = 2.0;    // Damping factor c

    // Traffic parameters
    double speed_limit = 65.0;      // Speed limit (mph)
    double max_density = 203.0;     // Maximum density (vehicles per mile)

    // Simulation mode
    bool cav_mode = true;           // true: full-kernel (CAV), false: half-kernel (HDV)
};

}  // namespace core
}  // namespace transSPH
