#pragma once
#include "vlx16s/Interfaces.hpp"

namespace vlx::core {

class ECU final : public IEcuController {
public:
    void step(double dt, const io::SensorData& in, io::ActuatorCommand& out) override;
    EcuMode mode() const override { return mode_; }

private:
    double computeInjection(const io::SensorData& in) const;
    double computeIgnition(const io::SensorData& in) const;

    EcuMode mode_ = EcuMode::Idle;
    static constexpr double kRevLimit = 7000.0;
    static constexpr double kOverheatC = 110.0;
};

} // namespace vlx::core
