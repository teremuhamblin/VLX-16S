#pragma once

namespace vlx::core {

struct EngineState {
    double rpm = 850.0;
    double coolantTempC = 20.0;
    double airTempC = 20.0;
    double load = 0.0;
};

class Engine {
public:
    void update(double dt, double throttle, double injectionMs);
    const EngineState& state() const { return state_; }

private:
    EngineState state_;
};

} // namespace vlx::core
