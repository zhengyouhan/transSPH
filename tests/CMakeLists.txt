# C++ unit tests

# Find or fetch Google Test
find_package(GTest QUIET)

if(NOT GTest_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    FetchContent_MakeAvailable(googletest)
endif()

# Test executables
add_executable(test_kernels test_kernels.cpp)
target_link_libraries(test_kernels PRIVATE transSPH GTest::gtest_main)

add_executable(test_geometry test_geometry.cpp)
target_link_libraries(test_geometry PRIVATE transSPH GTest::gtest_main)

add_executable(test_simulation test_simulation.cpp)
target_link_libraries(test_simulation PRIVATE transSPH GTest::gtest_main)

# Register tests with CTest
include(GoogleTest)
gtest_discover_tests(test_kernels)
gtest_discover_tests(test_geometry)
gtest_discover_tests(test_simulation)
