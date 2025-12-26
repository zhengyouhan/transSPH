#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"

#include <vector>
#include <unordered_map>

namespace transSPH {
namespace geometry {

/**
 * Spatial hash grid for fast neighbor queries.
 *
 * Reduces neighbor search from O(N²) to O(N) by partitioning
 * space into cells of size equal to the SPH support radius.
 */
class SpatialHashGrid {
public:
    explicit SpatialHashGrid(double cell_size);

    // Clear all particles from the grid
    void clear();

    // Insert a particle into the grid
    void insert(core::ParticleIndex idx, const core::Vec2& position);

    // Build grid from a vector of particles
    void build(const std::vector<core::Particle>& particles);

    // Find all neighbor indices within support radius of a position
    std::vector<core::ParticleIndex> find_neighbors(
        const core::Vec2& position,
        double radius) const;

    // Find neighbors for all particles (returns neighbor list per particle)
    std::vector<std::vector<core::ParticleIndex>> find_all_neighbors(
        const std::vector<core::Particle>& particles,
        double radius) const;

private:
    using CellKey = int64_t;

    CellKey compute_cell_key(const core::Vec2& position) const;
    std::pair<int32_t, int32_t> compute_cell_coords(const core::Vec2& position) const;

    double cell_size_;
    double inv_cell_size_;
    std::unordered_map<CellKey, std::vector<core::ParticleIndex>> cells_;
};

}  // namespace geometry
}  // namespace transSPH
