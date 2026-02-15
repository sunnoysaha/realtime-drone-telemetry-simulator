// DroneModel.cpp
#include "DroneModel.h"

void DroneModel::addObserver(IDroneObserver* obs) {
    std::lock_guard<std::mutex> lk(mtx_);
    observers_.push_back(obs);
}

void DroneModel::removeObserver(IDroneObserver* obs) {
    std::lock_guard<std::mutex> lk(mtx_);
    observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
}

void DroneModel::setState(const DroneState& s) {
    {
        std::lock_guard<std::mutex> lk(mtx_);
        state_ = s;
    }
    notify(s);
}

DroneState DroneModel::state() const {
    std::lock_guard<std::mutex> lk(mtx_);
    return state_;
}

void DroneModel::notify(const DroneState& s) {
    std::vector<IDroneObserver*> copy;
    {
        std::lock_guard<std::mutex> lk(mtx_);
        copy = observers_;
    }
    for (auto* o : copy) {
        if (o) o->onTelemetryUpdated(s);
    }
}