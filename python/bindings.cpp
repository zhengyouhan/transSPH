#include <pybind11/pybind11.h>
#include <pybind11/stl.h>
#include <pybind11/operators.h>

#include "transSPH/core/types.hpp"
#include "transSPH/core/particle.hpp"
#include "transSPH/core/parameters.hpp"
#include "transSPH/physics/kernels.hpp"
#include "transSPH/physics/forces.hpp"
#include "transSPH/geometry/bezier.hpp"
#include "transSPH/geometry/road.hpp"
#include "transSPH/geometry/spatial_hash.hpp"
#include "transSPH/simulation/particle_system.hpp"
#include "transSPH/simulation/integrator.hpp"
#include "transSPH/simulation/boundary.hpp"
#include "transSPH/simulation/simulator.hpp"
#include "transSPH/io/exporter.hpp"
#include "transSPH/io/config_loader.hpp"

namespace py = pybind11;

PYBIND11_MODULE(_transSPH, m) {
    m.doc() = "transSPH: SPH-based traffic simulation for CAV systems";

    // ==================== Core Types ====================
    py::class_<transSPH::core::Vec2>(m, "Vec2")
        .def(py::init<>())
        .def(py::init<double, double>())
        .def_readwrite("x", &transSPH::core::Vec2::x)
        .def_readwrite("y", &transSPH::core::Vec2::y)
        .def("__repr__", [](const transSPH::core::Vec2& v) {
            return "Vec2(" + std::to_string(v.x) + ", " + std::to_string(v.y) + ")";
        });

    py::class_<transSPH::core::AABB>(m, "AABB")
        .def(py::init<>())
        .def_readwrite("min", &transSPH::core::AABB::min)
        .def_readwrite("max", &transSPH::core::AABB::max);

    py::class_<transSPH::core::Particle>(m, "Particle")
        .def(py::init<>())
        .def_readwrite("x", &transSPH::core::Particle::x)
        .def_readwrite("y", &transSPH::core::Particle::y)
        .def_readwrite("vx", &transSPH::core::Particle::vx)
        .def_readwrite("vy", &transSPH::core::Particle::vy)
        .def_readwrite("ax", &transSPH::core::Particle::ax)
        .def_readwrite("ay", &transSPH::core::Particle::ay)
        .def_readwrite("density", &transSPH::core::Particle::density)
        .def_readwrite("mass", &transSPH::core::Particle::mass)
        .def_readwrite("road_id", &transSPH::core::Particle::road_id)
        .def_readwrite("cell_id", &transSPH::core::Particle::cell_id)
        .def_readwrite("active", &transSPH::core::Particle::active);

    py::class_<transSPH::core::SimulationParameters>(m, "SimulationParameters")
        .def(py::init<>())
        .def_readwrite("dt", &transSPH::core::SimulationParameters::dt)
        .def_readwrite("support_radius", &transSPH::core::SimulationParameters::support_radius)
        .def_readwrite("particle_mass", &transSPH::core::SimulationParameters::particle_mass)
        .def_readwrite("pressure_k", &transSPH::core::SimulationParameters::pressure_k)
        .def_readwrite("pressure_gamma", &transSPH::core::SimulationParameters::pressure_gamma)
        .def_readwrite("viscosity_mu", &transSPH::core::SimulationParameters::viscosity_mu)
        .def_readwrite("external_accel", &transSPH::core::SimulationParameters::external_accel)
        .def_readwrite("damping_factor", &transSPH::core::SimulationParameters::damping_factor)
        .def_readwrite("speed_limit", &transSPH::core::SimulationParameters::speed_limit)
        .def_readwrite("max_density", &transSPH::core::SimulationParameters::max_density)
        .def_readwrite("cav_mode", &transSPH::core::SimulationParameters::cav_mode);

    // ==================== Physics ====================
    py::class_<transSPH::physics::KernelFunctions>(m, "KernelFunctions")
        .def(py::init<double>(), py::arg("support_radius"))
        .def("poly6", &transSPH::physics::KernelFunctions::poly6)
        .def("poly6_gradient", &transSPH::physics::KernelFunctions::poly6_gradient)
        .def("spiky", &transSPH::physics::KernelFunctions::spiky)
        .def("spiky_gradient", &transSPH::physics::KernelFunctions::spiky_gradient)
        .def("viscosity", &transSPH::physics::KernelFunctions::viscosity)
        .def("viscosity_laplacian", &transSPH::physics::KernelFunctions::viscosity_laplacian)
        .def("support_radius", &transSPH::physics::KernelFunctions::support_radius);

    py::class_<transSPH::physics::ForceCalculator>(m, "ForceCalculator")
        .def(py::init<const transSPH::core::SimulationParameters&,
                      const transSPH::physics::KernelFunctions&>())
        .def("compute_density", &transSPH::physics::ForceCalculator::compute_density)
        .def("compute_pressure_force", &transSPH::physics::ForceCalculator::compute_pressure_force)
        .def("compute_viscosity_force", &transSPH::physics::ForceCalculator::compute_viscosity_force)
        .def("compute_external_force", &transSPH::physics::ForceCalculator::compute_external_force)
        .def("compute_acceleration", &transSPH::physics::ForceCalculator::compute_acceleration);

    // ==================== Geometry ====================
    py::class_<transSPH::geometry::BezierSpline::ControlPoints>(m, "BezierControlPoints")
        .def(py::init<>())
        .def_readwrite("p0", &transSPH::geometry::BezierSpline::ControlPoints::p0)
        .def_readwrite("p1", &transSPH::geometry::BezierSpline::ControlPoints::p1)
        .def_readwrite("p2", &transSPH::geometry::BezierSpline::ControlPoints::p2)
        .def_readwrite("p3", &transSPH::geometry::BezierSpline::ControlPoints::p3);

    py::class_<transSPH::geometry::BezierSpline>(m, "BezierSpline")
        .def(py::init<>())
        .def("add_segment", &transSPH::geometry::BezierSpline::add_segment)
        .def("evaluate", &transSPH::geometry::BezierSpline::evaluate)
        .def("tangent", &transSPH::geometry::BezierSpline::tangent)
        .def("normal", &transSPH::geometry::BezierSpline::normal)
        .def("arc_length", &transSPH::geometry::BezierSpline::arc_length)
        .def("num_segments", &transSPH::geometry::BezierSpline::num_segments);

    py::class_<transSPH::geometry::Road>(m, "Road")
        .def(py::init<transSPH::core::RoadIndex,
                      const transSPH::geometry::BezierSpline&,
                      double, int>())
        .def("id", &transSPH::geometry::Road::id)
        .def("width", &transSPH::geometry::Road::width)
        .def("num_lanes", &transSPH::geometry::Road::num_lanes)
        .def("centerline", &transSPH::geometry::Road::centerline)
        .def("position_at", &transSPH::geometry::Road::position_at)
        .def("tangent_at", &transSPH::geometry::Road::tangent_at)
        .def("contains", &transSPH::geometry::Road::contains)
        .def("project", &transSPH::geometry::Road::project);

    py::class_<transSPH::geometry::RoadNetwork>(m, "RoadNetwork")
        .def(py::init<>())
        .def("add_road", &transSPH::geometry::RoadNetwork::add_road)
        .def("get_road", &transSPH::geometry::RoadNetwork::get_road,
             py::return_value_policy::reference)
        .def("roads", &transSPH::geometry::RoadNetwork::roads,
             py::return_value_policy::reference)
        .def("find_road_at", &transSPH::geometry::RoadNetwork::find_road_at,
             py::return_value_policy::reference);

    py::class_<transSPH::geometry::SpatialHashGrid>(m, "SpatialHashGrid")
        .def(py::init<double>(), py::arg("cell_size"))
        .def("clear", &transSPH::geometry::SpatialHashGrid::clear)
        .def("insert", &transSPH::geometry::SpatialHashGrid::insert)
        .def("build", &transSPH::geometry::SpatialHashGrid::build)
        .def("find_neighbors", &transSPH::geometry::SpatialHashGrid::find_neighbors)
        .def("find_all_neighbors", &transSPH::geometry::SpatialHashGrid::find_all_neighbors);

    // ==================== Simulation ====================
    py::class_<transSPH::simulation::ParticleSystem>(m, "ParticleSystem")
        .def(py::init<size_t>(), py::arg("initial_capacity") = 10000)
        .def("add_particle", &transSPH::simulation::ParticleSystem::add_particle)
        .def("remove_particle", &transSPH::simulation::ParticleSystem::remove_particle)
        .def("clear", &transSPH::simulation::ParticleSystem::clear)
        .def("__getitem__", py::overload_cast<transSPH::core::ParticleIndex>(
            &transSPH::simulation::ParticleSystem::operator[]),
            py::return_value_policy::reference)
        .def("particles", py::overload_cast<>(
            &transSPH::simulation::ParticleSystem::particles),
            py::return_value_policy::reference)
        .def("num_particles", &transSPH::simulation::ParticleSystem::num_particles)
        .def("num_active", &transSPH::simulation::ParticleSystem::num_active);

    // Time integrators
    py::class_<transSPH::simulation::TimeIntegrator>(m, "TimeIntegrator");

    py::class_<transSPH::simulation::EulerIntegrator,
               transSPH::simulation::TimeIntegrator>(m, "EulerIntegrator")
        .def(py::init<>())
        .def("step", &transSPH::simulation::EulerIntegrator::step);

    py::class_<transSPH::simulation::SymplecticEulerIntegrator,
               transSPH::simulation::TimeIntegrator>(m, "SymplecticEulerIntegrator")
        .def(py::init<>())
        .def("step", &transSPH::simulation::SymplecticEulerIntegrator::step);

    py::class_<transSPH::simulation::LeapfrogIntegrator,
               transSPH::simulation::TimeIntegrator>(m, "LeapfrogIntegrator")
        .def(py::init<>())
        .def("step", &transSPH::simulation::LeapfrogIntegrator::step);

    // Boundary handling
    py::class_<transSPH::simulation::BoundaryHandler>(m, "BoundaryHandler")
        .def(py::init<const transSPH::geometry::RoadNetwork&>())
        .def("apply", &transSPH::simulation::BoundaryHandler::apply)
        .def("is_outside", &transSPH::simulation::BoundaryHandler::is_outside)
        .def("project_to_boundary", &transSPH::simulation::BoundaryHandler::project_to_boundary);

    py::class_<transSPH::simulation::ParticleGenerator::InflowCondition>(m, "InflowCondition")
        .def(py::init<>())
        .def_readwrite("road_id", &transSPH::simulation::ParticleGenerator::InflowCondition::road_id)
        .def_readwrite("flow_rate", &transSPH::simulation::ParticleGenerator::InflowCondition::flow_rate)
        .def_readwrite("initial_velocity", &transSPH::simulation::ParticleGenerator::InflowCondition::initial_velocity)
        .def_readwrite("lateral_spread", &transSPH::simulation::ParticleGenerator::InflowCondition::lateral_spread);

    py::class_<transSPH::simulation::ParticleGenerator>(m, "ParticleGenerator")
        .def(py::init<double, double>(),
             py::arg("particle_mass"),
             py::arg("particles_per_vehicle") = 10.0)
        .def("set_inflow", &transSPH::simulation::ParticleGenerator::set_inflow)
        .def("generate", &transSPH::simulation::ParticleGenerator::generate);

    // Main simulator
    py::class_<transSPH::simulation::Simulator::Statistics>(m, "SimulatorStatistics")
        .def_readonly("mean_density", &transSPH::simulation::Simulator::Statistics::mean_density)
        .def_readonly("mean_velocity", &transSPH::simulation::Simulator::Statistics::mean_velocity)
        .def_readonly("max_density", &transSPH::simulation::Simulator::Statistics::max_density)
        .def_readonly("min_velocity", &transSPH::simulation::Simulator::Statistics::min_velocity)
        .def_readonly("num_particles", &transSPH::simulation::Simulator::Statistics::num_particles);

    py::class_<transSPH::simulation::Simulator>(m, "Simulator")
        .def(py::init<const transSPH::core::SimulationParameters&,
                      const transSPH::geometry::RoadNetwork&>())
        .def("initialize", &transSPH::simulation::Simulator::initialize)
        .def("step", &transSPH::simulation::Simulator::step)
        .def("step_n", &transSPH::simulation::Simulator::step_n)
        .def("run_until", &transSPH::simulation::Simulator::run_until)
        .def("current_time", &transSPH::simulation::Simulator::current_time)
        .def("particles", py::overload_cast<>(
            &transSPH::simulation::Simulator::particles),
            py::return_value_policy::reference)
        .def("get_density_at", &transSPH::simulation::Simulator::get_density_at)
        .def("get_velocity_at", &transSPH::simulation::Simulator::get_velocity_at)
        .def("compute_statistics", &transSPH::simulation::Simulator::compute_statistics);

    // ==================== I/O ====================
    py::class_<transSPH::io::DataExporter>(m, "DataExporter");

    py::class_<transSPH::io::CSVExporter, transSPH::io::DataExporter>(m, "CSVExporter")
        .def(py::init<>())
        .def("export_frame", &transSPH::io::CSVExporter::export_frame);

    py::class_<transSPH::io::VTKExporter, transSPH::io::DataExporter>(m, "VTKExporter")
        .def(py::init<>())
        .def("export_frame", &transSPH::io::VTKExporter::export_frame);

    py::class_<transSPH::io::ConfigLoader>(m, "ConfigLoader")
        .def_static("load_parameters", &transSPH::io::ConfigLoader::load_parameters)
        .def_static("load_road_network", &transSPH::io::ConfigLoader::load_road_network)
        .def_static("save_parameters", &transSPH::io::ConfigLoader::save_parameters);
}
