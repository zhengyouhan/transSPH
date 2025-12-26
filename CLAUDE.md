# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

transSPH is a traffic simulator based on the Smoothed Particle Hydrodynamics (SPH) method, designed for simulating Connected Autonomous Vehicle (CAV)-enabled traffic systems. The project implements a force-driven continuum dynamics model that treats traffic flow as a 2D dynamic system with mutually-coupled vehicle interactions.

**Academic Reference**: See [docs/Force-Driven_Traffic_Simulation_for_a_Future_Connected_Autonomous_Vehicle-Enabled_Smart_Transportation_System.pdf](docs/Force-Driven_Traffic_Simulation_for_a_Future_Connected_Autonomous_Vehicle-Enabled_Smart_Transportation_System.pdf)

## Languages and Stack

- **Primary Languages**: C++ (core library), Python (bindings via pybind11)
- **Build System**: CMake 3.16+
- **C++ Standard**: C++17
- **Testing**: pytest (Python), GoogleTest (C++)
- **Type Hints**: Use where reasonable in Python code

## Build Commands

```bash
# Configure and build C++ library
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
cmake --build .

# Build with Python bindings (requires pybind11)
cmake .. -DTRANSSPH_BUILD_PYTHON=ON

# Run C++ tests
ctest --output-on-failure

# Run Python tests
pytest python/tests/

# Run a single Python test file
pytest python/tests/test_kernels.py -v

# Run a single C++ test
./build/bin/test_kernels
```

## Core Concepts

### Force-Driven Traffic Model

The simulation uses virtual forces to model vehicle interactions:

1. **External Forces**:
   - Acceleration field (g) - drives traffic toward destination
   - Damping force (fd = -cu) - limits speed to speed limit

2. **Internal Forces**:
   - Pressure force (fp) - models non-uniform density distribution, enables vehicles to move from high to low density areas
   - Viscosity force (fv) - makes velocity distribution uniform across the traffic flow

3. **Equation of Motion**:
   ```
   ρ(∂u/∂t) = ρ(g - cu) - ∇(kρ^γ) + ∇²(μu)
   ```
   This is analogous to Navier-Stokes equations for fluid dynamics.

### SPH (Smoothed Particle Hydrodynamics)

The continuous traffic flow is discretized using particles. Each particle represents a small volume of traffic (not necessarily a single vehicle) and carries:
- Position coordinates
- Density
- Acceleration
- Velocity
- Road ID

**Three smoothing kernels are used**:
- **Poly-6 kernel**: Default kernel for general computations
- **Spiky kernel**: For computing pressure force (fp) - has high gradient as r→0
- **Viscosity kernel**: For computing viscosity force (fv) - Laplacian has cone shape

### Key Model Parameters

From the paper (Table I):
- γ = 2.0 (for Greenshields model compatibility)
- Time step Δt = 0.025s
- Support radius h = 52ft
- Particle mass m = 40.0 (virtual quantity)
- Pressure coefficient k = 6.0
- Viscosity coefficient μ = 1.0 × 10⁴
- External acceleration g = 60.0
- Damping factor c = 2.0

## Architecture Principles

### Two-Dimensional Nature

Unlike traditional 1D traffic models, this model is inherently 2D, which:
- Automatically handles both longitudinal (along road) and lateral (lane-changing) traffic operations
- Models mutually-coupled vehicle interactions (not just following vehicle responding to leader)
- Can be downgraded to 1D for conventional Human Driven Vehicle (HDV) traffic using half-kernel specification

### Roadway Geometry

- Roadways are modeled using cubic Bézier splines at the center line
- Extended to 2D by specifying vertical span along the normal direction
- Roadway segments are divided into polygonal cells for simulation domain
- Cells extend beyond roadway by two support radii for proper boundary treatment

### CAV vs Conventional Traffic

**CAV-enabled traffic** (full-kernel):
- Two-way communication and collaborative linkages
- Neighborhood-wide information dissemination
- Vehicles spontaneously seek local optimal configurations

**Conventional traffic** (half-kernel):
- One-way coupled interactions (only leading vehicle affects follower)
- Summation only over particles in front of current particle
- Can incorporate classic fundamental diagrams (e.g., Greenshields)

## Development Guidelines

### General Rules

- Prefer clear, maintainable solutions over clever ones
- Do not introduce new dependencies without justification
- Explain reasoning before large changes
- Ask before deleting files or APIs
- If uncertain, propose options instead of choosing silently

### What Not to Do

- Do not remove existing comments unless incorrect
- Do not refactor unrelated code
- Do not write test files which are not in form of unittest
- Do not generate notes outside of [notes/](notes/) directory

### Testing

- Add or update tests when modifying behavior
- Use pytest for testing

### Numerical Simulation Considerations

When implementing SPH components:
- Use spatial hashing for fast neighbor search (O(N) instead of O(N²))
- Support radius h defines neighborhood for kernel evaluation
- Time integration should use explicit methods with stability constraints
- Boundary treatment uses project-and-reflect method for particles leaving roadway

### Performance

- SPH simulation with 2,000 particles takes ~15ms per timestep (single core)
- Consider GPU parallelization for large-scale simulations
- Spatial hashing is critical for performance with many particles

## Project Structure

```
transSPH/
├── include/transSPH/           # C++ public headers
│   ├── core/                   # Fundamental types
│   │   ├── types.hpp           # Vec2, AABB, type aliases
│   │   ├── particle.hpp        # Particle struct
│   │   └── parameters.hpp      # SimulationParameters with defaults
│   ├── physics/                # SPH physics
│   │   ├── kernels.hpp         # Poly-6, Spiky, Viscosity kernels
│   │   └── forces.hpp          # Force calculator (pressure, viscosity, external)
│   ├── geometry/               # Roadway geometry
│   │   ├── bezier.hpp          # Cubic Bézier splines
│   │   ├── road.hpp            # Road and RoadNetwork classes
│   │   └── spatial_hash.hpp    # Spatial hashing for O(N) neighbor search
│   ├── simulation/             # Simulation components
│   │   ├── particle_system.hpp # Particle management
│   │   ├── integrator.hpp      # Time integration (Euler, Symplectic, Leapfrog)
│   │   ├── boundary.hpp        # Boundary handling and particle generation
│   │   └── simulator.hpp       # Main simulation orchestrator
│   └── io/                     # Input/Output
│       ├── exporter.hpp        # CSV and VTK export
│       └── config_loader.hpp   # Load/save configuration
├── src/                        # C++ implementations (stub TODOs)
├── python/
│   ├── bindings.cpp            # Complete pybind11 bindings
│   ├── transSPH/__init__.py    # Python package
│   └── tests/                  # Python unit tests (pytest)
├── tests/                      # C++ unit tests (GoogleTest)
├── examples/                   # Example applications
├── CMakeLists.txt              # Build configuration
├── pyproject.toml              # Python project configuration
└── .gitignore


### Key Files

- [include/transSPH/simulation/simulator.hpp](include/transSPH/simulation/simulator.hpp) - Main simulation orchestrator
- [include/transSPH/physics/kernels.hpp](include/transSPH/physics/kernels.hpp) - SPH kernel functions
- [include/transSPH/physics/forces.hpp](include/transSPH/physics/forces.hpp) - Force computation
- [include/transSPH/core/parameters.hpp](include/transSPH/core/parameters.hpp) - Simulation parameters with defaults
- [python/bindings.cpp](python/bindings.cpp) - pybind11 interface definitions

## Domain-Specific Knowledge

### Traffic Modeling Context

- **Fundamental Diagram**: Relationship between density, velocity, and flow rate
- **Shockwave**: Congestion propagation pattern backward through traffic
- **Lane-changing**: Handled automatically via 2D pressure and viscosity forces
- **Traffic Capacity**: Maximum flow rate the system can handle
- **Greenshields Model**: Linear relationship between density and velocity (γ=2)

### SPH-Specific

- **Kernel Function**: Smoothing function W(r,h) that approximates delta function
- **Support Radius**: Distance h beyond which kernel function is zero
- **Lagrangian Method**: Follows particles through space (not grid-based)
- **Particle Mass**: Virtual quantity related to traffic volume (not physical mass)

### Boundary Conditions

- Traffic flow rate at starting end determines particle generation rate
- Velocity constraints can model accidents, traffic signals, or other control measures
- Ghost particles outside roadway boundary smooth the density/velocity field
