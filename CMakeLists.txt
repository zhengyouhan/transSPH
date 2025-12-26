cmake_minimum_required(VERSION 3.16)
project(transSPH
    VERSION 0.1.0
    DESCRIPTION "SPH-based traffic simulation for CAV systems"
    LANGUAGES CXX
)

# C++ Standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Options
option(TRANSSPH_BUILD_TESTS "Build C++ tests" ON)
option(TRANSSPH_BUILD_PYTHON "Build Python bindings" ON)
option(TRANSSPH_BUILD_EXAMPLES "Build examples" ON)

# Export compile commands for IDE integration
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Output directories
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Include paths
include_directories(${CMAKE_SOURCE_DIR}/include)

# Collect source files
set(TRANSSPH_SOURCES
    src/core/particle.cpp
    src/physics/kernels.cpp
    src/physics/forces.cpp
    src/geometry/bezier.cpp
    src/geometry/road.cpp
    src/geometry/spatial_hash.cpp
    src/simulation/particle_system.cpp
    src/simulation/integrator.cpp
    src/simulation/boundary.cpp
    src/simulation/simulator.cpp
    src/io/exporter.cpp
    src/io/config_loader.cpp
)

# Create the main library
add_library(transSPH STATIC ${TRANSSPH_SOURCES})
target_include_directories(transSPH PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

# Compiler warnings
if(MSVC)
    target_compile_options(transSPH PRIVATE /W4)
else()
    target_compile_options(transSPH PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Python bindings
if(TRANSSPH_BUILD_PYTHON)
    find_package(Python3 COMPONENTS Interpreter Development REQUIRED)
    find_package(pybind11 CONFIG)

    if(pybind11_FOUND)
        pybind11_add_module(_transSPH python/bindings.cpp)
        target_link_libraries(_transSPH PRIVATE transSPH)

        # Copy to python package directory
        add_custom_command(TARGET _transSPH POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
                $<TARGET_FILE:_transSPH>
                ${CMAKE_SOURCE_DIR}/python/transSPH/
        )
    else()
        message(WARNING "pybind11 not found, Python bindings will not be built")
    endif()
endif()

# C++ Tests
if(TRANSSPH_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# Examples
if(TRANSSPH_BUILD_EXAMPLES)
    add_subdirectory(examples)
endif()

# Installation
install(TARGETS transSPH
    EXPORT transSPHTargets
    LIBRARY DESTINATION lib
    ARCHIVE DESTINATION lib
    RUNTIME DESTINATION bin
    INCLUDES DESTINATION include
)

install(DIRECTORY include/transSPH
    DESTINATION include
)

install(EXPORT transSPHTargets
    FILE transSPHTargets.cmake
    NAMESPACE transSPH::
    DESTINATION lib/cmake/transSPH
)

# Package config
include(CMakePackageConfigHelpers)
write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/transSPHConfigVersion.cmake"
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)

configure_package_config_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/transSPHConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/transSPHConfig.cmake"
    INSTALL_DESTINATION lib/cmake/transSPH
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/transSPHConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/transSPHConfigVersion.cmake"
    DESTINATION lib/cmake/transSPH
)
