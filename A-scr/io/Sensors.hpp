#pragma once
#include "core/Engine.hpp"

namespace vlx::io {

struct SensorData {
    double rpm = 0.0;
    double throttle = 0.0;
    double coolantTempC = 0.0;
    double airTempC = 0.0;
};

class Sensors {
public:
    void setThrottle(double t) { throttle_ = t; }
    SensorData read(const core::EngineState& s) const;

private:
    double throttle_ = 0.0;
};

} // namespace vlx::io
