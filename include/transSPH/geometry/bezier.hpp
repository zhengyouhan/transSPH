#pragma once

#include "transSPH/core/types.hpp"

#include <vector>

namespace transSPH {
namespace geometry {

/**
 * Cubic Bézier spline for modeling roadway center lines.
 *
 * A roadway is represented as a sequence of connected cubic Bézier curves.
 */
class BezierSpline {
public:
    struct ControlPoints {
        core::Vec2 p0, p1, p2, p3;  // Four control points for cubic Bézier
    };

    BezierSpline() = default;

    // Add a cubic Bézier segment
    void add_segment(const ControlPoints& points);

    // Evaluate position at parameter t ∈ [0, total_segments]
    core::Vec2 evaluate(double t) const;

    // Evaluate tangent vector at parameter t
    core::Vec2 tangent(double t) const;

    // Evaluate normal vector at parameter t (perpendicular to tangent)
    core::Vec2 normal(double t) const;

    // Get total arc length (approximate)
    double arc_length() const;

    // Get number of segments
    size_t num_segments() const { return segments_.size(); }

private:
    std::vector<ControlPoints> segments_;
};

}  // namespace geometry
}  // namespace transSPH
