#include "vlx16s/Sensors.hpp"

namespace vlx::io {

SensorData Sensors::read(const core::EngineState& s) const {
    SensorData d;
    d.rpm = s.rpm;
    d.throttle = throttle_;
    d.coolantTempC = s.coolantTempC;
    d.airTempC = s.airTempC;
    return d;
}

} // namespace vlx::io
