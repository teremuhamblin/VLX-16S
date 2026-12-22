#pragma once
#include "vlx16s/Interfaces.hpp"

namespace vlx::core {

class Engine final : public IEngineModel {
public:
    void update(double dt, double throttle, double injectionMs) override;
    const EngineState& state() const override { return state_; }

private:
    EngineState state_;
};

} // namespace vlx::core
