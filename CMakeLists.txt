cmake_minimum_required(VERSION 3.20)
project(DroneTelemetrySimulator VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt
find_package(Qt6 REQUIRED COMPONENTS Widgets)
qt_standard_project_setup()

add_library(drone_core
    src/core/DroneState.h
    src/core/IDroneObserver.h
    src/core/DroneModel.h
    src/core/DroneModel.cpp
    src/core/Logger.h
    src/core/Logger.cpp
    src/core/Strategies.h
    src/core/Strategies.cpp
    src/core/DroneSimulator.h
    src/core/DroneSimulator.cpp
    src/core/DroneSimulatorFactory.h
    src/core/DroneSimulatorFactory.cpp
)
target_include_directories(drone_core PUBLIC src)

add_executable(DroneTelemetryApp
    src/main.cpp
    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/MainWindow.ui
)
target_link_libraries(DroneTelemetryApp PRIVATE Qt6::Widgets drone_core)

enable_testing()
add_subdirectory(tests)
