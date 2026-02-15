#include <gtest/gtest.h>
#include "../src/core/DroneModel.h"
#include "../src/core/DroneSimulator.h"
#include "../src/core/Strategies.h"
#include <atomic>
#include <thread>

class CountingObserver : public IDroneObserver {
public:
    void onTelemetryUpdated(const DroneState&) override { count++; }
    std::atomic<int> count{0};
};

TEST(Simulation, UpdatesEveryTickAndDrainsBattery) {
    auto model = std::make_shared<DroneModel>();
    CountingObserver obs;
    model->addObserver(&obs);

    DroneState s = model->state();
    s.batteryPct = 100.0;
    model->setState(s);

    DroneSimulator sim(model, std::make_unique<RandomWalkStrategy>());
    sim.start();

    std::this_thread::sleep_for(std::chrono::milliseconds(1200));
    sim.stop();

    auto after = model->state();
    EXPECT_GE(obs.count.load(), 2);         // should tick a few times
    EXPECT_LT(after.batteryPct, 100.0);     // battery drains
}

TEST(Simulation, FailureDropsGPSAndFastBatteryDrain) {
    auto model = std::make_shared<DroneModel>();
    DroneState s = model->state();
    s.batteryPct = 50.0;
    s.gpsFix = GPSFixStatus::Fix3D;
    model->setState(s);

    DroneSimulator sim(model, std::make_unique<HoverStrategy>());
    sim.setFailureMode(true);
    sim.start();

    std::this_thread::sleep_for(std::chrono::milliseconds(600));
    sim.stop();

    auto after = model->state();
    EXPECT_EQ(after.gpsFix, GPSFixStatus::NoFix);
    EXPECT_LT(after.batteryPct, 50.0);
}