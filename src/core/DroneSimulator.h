// DroneSimulator.h
#pragma once
#include <atomic>
#include <thread>
#include <chrono>
#include <memory>
#include "DroneModel.h"
#include "Strategies.h"

class DroneSimulator {
public:
    DroneSimulator(std::shared_ptr<DroneModel> model,
                  std::unique_ptr<IMovementStrategy> strategy);

    ~DroneSimulator();

    void start();
    void stop();

    void setFailureMode(bool on);
    void setStrategy(std::unique_ptr<IMovementStrategy> s);

private:
    void runLoop();

    std::shared_ptr<DroneModel> model_;
    std::mutex stratMtx_;
    std::unique_ptr<IMovementStrategy> strategy_;

    std::atomic<bool> running_{false};
    std::atomic<bool> failure_{false};
    std::thread worker_;
};