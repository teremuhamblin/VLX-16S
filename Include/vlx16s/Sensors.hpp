#pragma once
#include "vlx16s/Interfaces.hpp"

namespace vlx::io {

class Sensors final : public ISensorSource {
public:
    void setThrottle(double t) { throttle_ = t; }
    SensorData read(const core::EngineState& s) const override;

private:
    double throttle_ = 0.0;
};

} // namespace vlx::io
