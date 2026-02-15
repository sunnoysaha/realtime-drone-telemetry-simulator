// DroneSimulatorFactory.cpp
#include "DroneSimulatorFactory.h"
#include "Strategies.h"

std::unique_ptr<DroneSimulator> DroneSimulatorFactory::create(
    const std::shared_ptr<DroneModel>& model,
    const std::string& strategyName
) {
    if (strategyName == "Hover") {
        return std::make_unique<DroneSimulator>(model, std::make_unique<HoverStrategy>());
    }
    // default
    return std::make_unique<DroneSimulator>(model, std::make_unique<RandomWalkStrategy>());
}