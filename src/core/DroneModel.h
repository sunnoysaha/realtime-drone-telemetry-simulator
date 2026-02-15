// DroneModel.h
#pragma once
#include <mutex>
#include <vector>
#include <algorithm>
#include "DroneState.h"
#include "IDroneObserver.h"

class DroneModel {
public:
    void addObserver(IDroneObserver* obs);
    void removeObserver(IDroneObserver* obs);

    void setState(const DroneState& s);
    DroneState state() const;

private:
    void notify(const DroneState& s);

    mutable std::mutex mtx_;
    DroneState state_{};
    std::vector<IDroneObserver*> observers_;
};