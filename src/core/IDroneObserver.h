#pragma once
#include "DroneState.h"

class IDroneObserver {
public:
    virtual ~IDroneObserver() = default;
    virtual void onTelemetryUpdated(const DroneState& state) = 0;
};