// DroneSimulator.cpp
#include "DroneSimulator.h"
#include "Logger.h"
#include <algorithm>

DroneSimulator::DroneSimulator(std::shared_ptr<DroneModel> model,
                               std::unique_ptr<IMovementStrategy> strategy)
: model_(std::move(model)), strategy_(std::move(strategy)) {}

DroneSimulator::~DroneSimulator() {
    stop();
}

void DroneSimulator::start() {
    if (running_.exchange(true)) return;
    Logger::instance().info("Simulator started");
    worker_ = std::thread(&DroneSimulator::runLoop, this);
}

void DroneSimulator::stop() {
    if (!running_.exchange(false)) return;
    Logger::instance().info("Simulator stopping...");
    if (worker_.joinable()) worker_.join();
    Logger::instance().info("Simulator stopped");
}

void DroneSimulator::setFailureMode(bool on) {
    failure_.store(on);
    Logger::instance().info(std::string("Failure mode: ") + (on ? "ON" : "OFF"));
}

void DroneSimulator::setStrategy(std::unique_ptr<IMovementStrategy> s) {
    std::lock_guard<std::mutex> lk(stratMtx_);
    strategy_ = std::move(s);
    Logger::instance().info("Strategy updated");
}

void DroneSimulator::runLoop() {
    using clock = std::chrono::steady_clock;
    auto prev = clock::now();

    while (running_.load()) {
        auto now = clock::now();
        std::chrono::duration<double> dt = now - prev;
        prev = now;

        DroneState s = model_->state();

        const bool fail = failure_.load();
        s.failure = fail;

        if (fail) {
            s.gpsFix = GPSFixStatus::NoFix;
            s.batteryPct = std::max(0.0, s.batteryPct - 5.0); // fast drain per tick
        } else {
            // normal drain
            s.batteryPct = std::max(0.0, s.batteryPct - 0.2);
            if (s.gpsFix == GPSFixStatus::NoFix) s.gpsFix = GPSFixStatus::Fix3D;
        }

        {
            std::lock_guard<std::mutex> lk(stratMtx_);
            if (strategy_) strategy_->step(s, dt.count());
        }

        model_->setState(s);

        // requirement: update every 500ms :contentReference[oaicite:1]{index=1}
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }
}