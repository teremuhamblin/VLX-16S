#pragma once

namespace vlx::core {

struct EngineState {
    double rpm          = 850.0;
    double coolantTempC = 20.0;
    double airTempC     = 20.0;
    double load         = 0.0;
};

enum class EcuMode { Idle, Normal, LimpHome, RevLimit };

} // namespace vlx::core

namespace vlx::io {

struct SensorData {
    double rpm          = 0.0;
    double throttle     = 0.0;   // 0.0 - 1.0
    double coolantTempC = 0.0;
    double airTempC     = 0.0;
};

struct ActuatorCommand {
    double injectionMs        = 0.0;
    double ignitionAdvanceDeg = 0.0;
    bool   fanOn              = false;
};

} // namespace vlx::io
