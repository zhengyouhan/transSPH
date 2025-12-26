"""
transSPH: SPH-based traffic simulation for Connected Autonomous Vehicle systems.

This package provides Python bindings to the C++ transSPH library for simulating
traffic flow using Smoothed Particle Hydrodynamics methods.
"""

from .._transSPH import (
    # Core types
    Vec2,
    AABB,
    Particle,
    SimulationParameters,

    # Physics
    KernelFunctions,
    ForceCalculator,

    # Geometry
    BezierControlPoints,
    BezierSpline,
    Road,
    RoadNetwork,
    SpatialHashGrid,

    # Simulation
    ParticleSystem,
    TimeIntegrator,
    EulerIntegrator,
    SymplecticEulerIntegrator,
    LeapfrogIntegrator,
    BoundaryHandler,
    InflowCondition,
    ParticleGenerator,
    Simulator,
    SimulatorStatistics,

    # I/O
    DataExporter,
    CSVExporter,
    VTKExporter,
    ConfigLoader,
)

__version__ = "0.1.0"
__all__ = [
    # Core types
    "Vec2",
    "AABB",
    "Particle",
    "SimulationParameters",

    # Physics
    "KernelFunctions",
    "ForceCalculator",

    # Geometry
    "BezierControlPoints",
    "BezierSpline",
    "Road",
    "RoadNetwork",
    "SpatialHashGrid",

    # Simulation
    "ParticleSystem",
    "TimeIntegrator",
    "EulerIntegrator",
    "SymplecticEulerIntegrator",
    "LeapfrogIntegrator",
    "BoundaryHandler",
    "InflowCondition",
    "ParticleGenerator",
    "Simulator",
    "SimulatorStatistics",

    # I/O
    "DataExporter",
    "CSVExporter",
    "VTKExporter",
    "ConfigLoader",
]
