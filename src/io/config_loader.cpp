#include "transSPH/io/config_loader.hpp"

namespace transSPH {
namespace io {

core::SimulationParameters ConfigLoader::load_parameters(const std::string& filename) {
    // TODO: Load parameters from JSON file
    return {};
}

geometry::RoadNetwork ConfigLoader::load_road_network(const std::string& filename) {
    // TODO: Load road network from file
    return {};
}

void ConfigLoader::save_parameters(const core::SimulationParameters& params,
                                   const std::string& filename) {
    // TODO: Save parameters to JSON file
}

}  // namespace io
}  // namespace transSPH
