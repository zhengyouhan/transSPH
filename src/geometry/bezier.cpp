#include "transSPH/geometry/bezier.hpp"

namespace transSPH {
namespace geometry {

void BezierSpline::add_segment(const ControlPoints& points) {
    // TODO: Add segment to spline
}

core::Vec2 BezierSpline::evaluate(double t) const {
    // TODO: Evaluate B(t) = (1-t)^3*P0 + 3(1-t)^2*t*P1 + 3(1-t)*t^2*P2 + t^3*P3
    return {};
}

core::Vec2 BezierSpline::tangent(double t) const {
    // TODO: Evaluate derivative dB/dt
    return {};
}

core::Vec2 BezierSpline::normal(double t) const {
    // TODO: Return perpendicular to tangent
    return {};
}

double BezierSpline::arc_length() const {
    // TODO: Compute approximate arc length
    return 0.0;
}

}  // namespace geometry
}  // namespace transSPH
