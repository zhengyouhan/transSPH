# Example applications

add_executable(simple_road simple_road.cpp)
target_link_libraries(simple_road PRIVATE transSPH)

add_executable(highway_simulation highway_simulation.cpp)
target_link_libraries(highway_simulation PRIVATE transSPH)
