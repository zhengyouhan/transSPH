#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/geometry/bezier.hpp"

#include <vector>

namespace transSPH {
namespace geometry {

/**
 * Represents a roadway segment with geometry and lane information.
 */
class Road {
public:
    Road(core::RoadIndex id, const BezierSpline& centerline, double width, int num_lanes);

    core::RoadIndex id() const { return id_; }
    double width() const { return width_; }
    int num_lanes() const { return num_lanes_; }

    // Get centerline spline
    const BezierSpline& centerline() const { return centerline_; }

    // Get position at parameter t and lateral offset (0 = center, ±width/2 = edges)
    core::Vec2 position_at(double t, double lateral_offset) const;

    // Get tangent direction at parameter t
    core::Vec2 tangent_at(double t) const;

    // Check if a point is within the road boundaries
    bool contains(const core::Vec2& point) const;

    // Project a point onto the road, returning (t, lateral_offset)
    std::pair<double, double> project(const core::Vec2& point) const;

private:
    core::RoadIndex id_;
    BezierSpline centerline_;
    double width_;
    int num_lanes_;
};

/**
 * Represents a network of connected roads.
 */
class RoadNetwork {
public:
    RoadNetwork() = default;

    void add_road(const Road& road);
    const Road* get_road(core::RoadIndex id) const;
    const std::vector<Road>& roads() const { return roads_; }

    // Find which road contains a given point
    const Road* find_road_at(const core::Vec2& point) const;

private:
    std::vector<Road> roads_;
};

}  // namespace geometry
}  // namespace transSPH
