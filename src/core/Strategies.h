// Strategies.h
#pragma once
#include "DroneState.h"
#include <random>

class IMovementStrategy {
public:
    virtual ~IMovementStrategy() = default;
    virtual void step(DroneState& s, double dtSeconds) = 0;
};

class HoverStrategy : public IMovementStrategy {
public:
    void step(DroneState& s, double dtSeconds) override;
};

class RandomWalkStrategy : public IMovementStrategy {
public:
    RandomWalkStrategy();
    void step(DroneState& s, double dtSeconds) override;
private:
    std::mt19937 rng_;
    std::uniform_real_distribution<double> drift_;
    std::uniform_real_distribution<double> accel_;
};