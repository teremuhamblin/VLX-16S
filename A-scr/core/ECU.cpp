#include "vlx16s/ECU.hpp"
#include <algorithm>

namespace vlx::core {

double ECU::computeInjection(const io::SensorData& in) const {
    const double base = 1.5 + in.throttle * 8.0;
    const double tempCorr = in.coolantTempC < 60.0 ? 1.0 + (60.0 - in.coolantTempC) * 0.01 : 1.0;
    return base * tempCorr;
}

double ECU::computeIgnition(const io::SensorData& in) const {
    const double advance = 10.0 + (in.rpm / 8000.0) * 25.0 - in.throttle * 5.0;
    return std::clamp(advance, 5.0, 40.0);
}

void ECU::step(double, const io::SensorData& in, io::ActuatorCommand& out) {
    if (in.coolantTempC > kOverheatC)      mode_ = EcuMode::LimpHome;
    else if (in.rpm > kRevLimit)           mode_ = EcuMode::RevLimit;
    else if (in.throttle < 0.02)           mode_ = EcuMode::Idle;
    else                                   mode_ = EcuMode::Normal;

    switch (mode_) {
        case EcuMode::RevLimit:
            out.injectionMs = 0.0;
            break;
        case EcuMode::LimpHome:
            out.injectionMs = std::min(computeInjection(in), 4.0);
            break;
        case EcuMode::Idle:
            out.injectionMs = in.rpm < 850.0 ? 2.5 : 1.8;
            break;
        case EcuMode::Normal:
            out.injectionMs = computeInjection(in);
            break;
    }
    out.ignitionAdvanceDeg = computeIgnition(in);
    out.fanOn = in.coolantTempC > 95.0;
}

} // namespace vlx::core
