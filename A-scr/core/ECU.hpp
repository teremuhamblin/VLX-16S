#pragma once
#include "core/Engine.hpp"
#include "io/Sensors.hpp"
#include "io/Actuators.hpp"

namespace vlx::core {

enum class EcuMode { Idle, Normal, LimpHome, RevLimit };

class ECU {
public:
    ECU() = default;
    void step(double dt, const io::SensorData& in, io::ActuatorCommand& out);
    EcuMode mode() const { return mode_; }

private:
    double computeInjection(const io::SensorData& in) const;
    double computeIgnition(const io::SensorData& in) const;

    EcuMode mode_ = EcuMode::Idle;
    static constexpr double kRevLimit = 7000.0;
    static constexpr double kOverheatC = 110.0;
};

} // namespace vlx::core
