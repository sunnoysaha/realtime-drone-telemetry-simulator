// DroneSimulatorFactory.h
#pragma once
#include <memory>
#include <string>
#include "DroneSimulator.h"

class DroneSimulatorFactory {
public:
    static std::unique_ptr<DroneSimulator> create(
        const std::shared_ptr<DroneModel>& model,
        const std::string& strategyName
    );
};