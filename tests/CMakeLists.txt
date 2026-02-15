include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_executable(drone_tests
  test_simulation.cpp
)
target_link_libraries(drone_tests PRIVATE GTest::gtest_main drone_core)

include(GoogleTest)
gtest_discover_tests(drone_tests)