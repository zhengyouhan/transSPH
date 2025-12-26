#pragma once

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"

#include <string>
#include <vector>

namespace transSPH {
namespace io {

/**
 * Export simulation data to various formats for analysis and visualization.
 */
class DataExporter {
public:
    virtual ~DataExporter() = default;

    virtual void export_frame(const std::vector<core::Particle>& particles,
                              double time,
                              const std::string& filename) = 0;
};

/**
 * Export to CSV format for data analysis.
 */
class CSVExporter : public DataExporter {
public:
    void export_frame(const std::vector<core::Particle>& particles,
                      double time,
                      const std::string& filename) override;
};

/**
 * Export to VTK format for ParaView visualization.
 */
class VTKExporter : public DataExporter {
public:
    void export_frame(const std::vector<core::Particle>& particles,
                      double time,
                      const std::string& filename) override;
};

}  // namespace io
}  // namespace transSPH
