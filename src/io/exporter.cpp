#include "transSPH/io/exporter.hpp"

namespace transSPH {
namespace io {

void CSVExporter::export_frame(const std::vector<core::Particle>& particles,
                               double time,
                               const std::string& filename) {
    // TODO: Export particle data to CSV
}

void VTKExporter::export_frame(const std::vector<core::Particle>& particles,
                               double time,
                               const std::string& filename) {
    // TODO: Export particle data to VTK format
}

}  // namespace io
}  // namespace transSPH
