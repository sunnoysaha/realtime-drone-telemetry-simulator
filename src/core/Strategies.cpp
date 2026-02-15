// Strategies.cpp
#include "Strategies.h"
#include <cmath>

static double wrap360(double deg) {
    while (deg < 0) deg += 360;
    while (deg >= 360) deg -= 360;
    return deg;
}

void HoverStrategy::step(DroneState& s, double dtSeconds) {
    // Slight heading drift, almost no movement
    s.headingDeg = wrap360(s.headingDeg + 2.0 * dtSeconds);
    s.speedMps = 0.2; // tiny drift
    // very tiny location change
    s.latitude  += 0.000001 * dtSeconds;
    s.longitude += 0.000001 * dtSeconds;
}

RandomWalkStrategy::RandomWalkStrategy()
: rng_(std::random_device{}()),
  drift_(-5.0, 5.0),
  accel_(-0.5, 0.7) {}

void RandomWalkStrategy::step(DroneState& s, double dtSeconds) {
    s.headingDeg = wrap360(s.headingDeg + drift_(rng_) * dtSeconds);
    s.speedMps = std::max(0.0, std::min(25.0, s.speedMps + accel_(rng_)));

    // Convert speed + heading into lat/lon deltas (very rough)
    const double rad = s.headingDeg * (3.1415926535 / 180.0);
    const double meters = s.speedMps * dtSeconds;

    // Approx: 1 deg lat ~ 111km, 1 deg lon ~ 111km*cos(lat)
    const double dLat = (meters * std::cos(rad)) / 111000.0;
    const double dLon = (meters * std::sin(rad)) / (111000.0 * std::cos(s.latitude * (3.1415926535/180.0)));

    s.latitude += dLat;
    s.longitude += dLon;

    // Altitude small changes
    s.altitude = std::max(0.0, s.altitude + drift_(rng_) * 0.2 * dtSeconds);
}