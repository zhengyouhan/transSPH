#pragma once

#include "transSPH/core/parameters.hpp"
#include "transSPH/geometry/road.hpp"

#include <string>

namespace transSPH {
namespace io {

/**
 * Load simulation configuration from files.
 */
class ConfigLoader {
public:
    // Load simulation parameters from JSON
    static core::SimulationParameters load_parameters(const std::string& filename);

    // Load road network from file
    static geometry::RoadNetwork load_road_network(const std::string& filename);

    // Save parameters to JSON
    static void save_parameters(const core::SimulationParameters& params,
                                const std::string& filename);
};

}  // namespace io
}  // namespace transSPH
