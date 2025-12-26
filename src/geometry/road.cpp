#include "transSPH/geometry/road.hpp"

namespace transSPH {
namespace geometry {

Road::Road(core::RoadIndex id, const BezierSpline& centerline, double width, int num_lanes)
    : id_(id), centerline_(centerline), width_(width), num_lanes_(num_lanes) {
}

core::Vec2 Road::position_at(double t, double lateral_offset) const {
    // TODO: Compute position at (t, offset) in road coordinates
    return {};
}

core::Vec2 Road::tangent_at(double t) const {
    // TODO: Get tangent from centerline
    return {};
}

bool Road::contains(const core::Vec2& point) const {
    // TODO: Check if point is within road boundaries
    return false;
}

std::pair<double, double> Road::project(const core::Vec2& point) const {
    // TODO: Project point onto road and return (t, offset)
    return {0.0, 0.0};
}

void RoadNetwork::add_road(const Road& road) {
    // TODO: Add road to network
}

const Road* RoadNetwork::get_road(core::RoadIndex id) const {
    // TODO: Find road by ID
    return nullptr;
}

const Road* RoadNetwork::find_road_at(const core::Vec2& point) const {
    // TODO: Find road containing point
    return nullptr;
}

}  // namespace geometry
}  // namespace transSPH
