#include "vlx16s/Engine.hpp"
#include <algorithm>

namespace vlx::core {

void Engine::update(double dt, double throttle, double injectionMs) {
    const double torque = injectionMs * 120.0 * (0.3 + throttle);
    const double drag = state_.rpm * 0.35;
    state_.rpm += (torque - drag) * dt;
    state_.rpm = std::clamp(state_.rpm, 600.0, 8000.0);

    state_.load = std::clamp(throttle * (state_.rpm / 8000.0), 0.0, 1.0);

    const double heat = state_.load * 2.0 + 0.2;
    const double cooling = (state_.coolantTempC - state_.airTempC) * 0.02;
    state_.coolantTempC += (heat - cooling) * dt;
}

} // namespace vlx::core
