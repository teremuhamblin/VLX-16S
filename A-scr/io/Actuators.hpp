#pragma once
#include <iosfwd>

namespace vlx::io {

struct ActuatorCommand {
    double injectionMs = 0.0;
    double ignitionAdvanceDeg = 0.0;
    bool fanOn = false;
};

class Actuators {
public:
    void apply(const ActuatorCommand& cmd);
    const ActuatorCommand& last() const { return last_; }

private:
    ActuatorCommand last_;
};

} // namespace vlx::io
