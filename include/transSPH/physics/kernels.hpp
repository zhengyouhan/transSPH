#pragma once

#include "transSPH/core/types.hpp"

namespace transSPH {
namespace physics {

/**
 * SPH Kernel functions for traffic simulation.
 *
 * Three kernels are used:
 * - Poly-6: Default kernel for density computation
 * - Spiky: For pressure force (high gradient as r→0)
 * - Viscosity: For viscosity force (positive Laplacian)
 */
class KernelFunctions {
public:
    explicit KernelFunctions(double support_radius);

    // Poly-6 kernel and derivatives (2D)
    double poly6(double r) const;
    core::Vec2 poly6_gradient(const core::Vec2& r_vec) const;

    // Spiky kernel and derivatives (2D)
    double spiky(double r) const;
    core::Vec2 spiky_gradient(const core::Vec2& r_vec) const;

    // Viscosity kernel and derivatives (2D)
    double viscosity(double r) const;
    double viscosity_laplacian(double r) const;

    // 1D kernels for conventional traffic (half-kernel mode)
    double poly6_1d(double x) const;
    double spiky_gradient_1d(double x) const;
    double viscosity_laplacian_1d(double x) const;

    double support_radius() const { return h_; }

private:
    double h_;              // Support radius
    double h2_;             // h^2
    double h4_;             // h^4
    double h5_;             // h^5
    double h7_;             // h^7
    double h8_;             // h^8

    // Precomputed normalization constants
    double poly6_coeff_;
    double spiky_coeff_;
    double viscosity_coeff_;
};

}  // namespace physics
}  // namespace transSPH
