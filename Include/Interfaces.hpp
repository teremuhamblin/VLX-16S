#pragma once
#include "vlx16s/Types.hpp"

namespace vlx {

class IEngineModel {
public:
    virtual ~IEngineModel() = default;
    virtual void update(double dt, double throttle, double injectionMs) = 0;
    virtual const core::EngineState& state() const = 0;
};

class IEcuController {
public:
    virtual ~IEcuController() = default;
    virtual void step(double dt, const io::SensorData& in, io::ActuatorCommand& out) = 0;
    virtual core::EcuMode mode() const = 0;
};

class ISensorSource {
public:
    virtual ~ISensorSource() = default;
    virtual io::SensorData read(const core::EngineState& state) const = 0;
};

class IActuatorSink {
public:
    virtual ~IActuatorSink() = default;
    virtual void apply(const io::ActuatorCommand& cmd) = 0;
};

} // namespace vlx
