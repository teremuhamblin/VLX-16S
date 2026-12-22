#pragma once
#include "vlx16s/Interfaces.hpp"

namespace vlx::io {

class Actuators final : public IActuatorSink {
public:
    void apply(const ActuatorCommand& cmd) override { last_ = cmd; }
    const ActuatorCommand& last() const { return last_; }

private:
    ActuatorCommand last_;
};

} // namespace vlx::io
