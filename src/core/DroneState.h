#pragma once
#include <string>

enum class GPSFixStatus { NoFix, Fix2D, Fix3D };

inline std::string to_string(GPSFixStatus s) {
    switch (s) {
        case GPSFixStatus::NoFix: return "No Fix";
        case GPSFixStatus::Fix2D: return "2D";
        case GPSFixStatus::Fix3D: return "3D";
    }
    return "Unknown";
}

struct DroneState {
    int droneId{1};
    double latitude{18.5204};
    double longitude{73.8567};
    double altitude{120.0};
    double headingDeg{0.0};
    double speedMps{0.0};
    double batteryPct{100.0};
    GPSFixStatus gpsFix{GPSFixStatus::Fix3D};
    bool failure{false};
};