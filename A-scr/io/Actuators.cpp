#include "vlx16s/Actuators.hpp"

namespace vlx::io {

void Actuators::apply(const ActuatorCommand& cmd) {
    last_ = cmd;
}

} // namespace vlx::io
