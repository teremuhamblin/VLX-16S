#include <iostream>
#include <iomanip>
#include "core/Engine.hpp"
#include "core/ECU.hpp"
#include "io/Sensors.hpp"
#include "io/Actuators.hpp"

int main() {
    using namespace vlx;

    core::Engine engine;
    core::ECU ecu;
    io::Sensors sensors;
    io::Actuators actuators;

    constexpr double dt = 0.01;
    constexpr int steps = 3000;

    std::cout << "VLX-16S - Tactical Engine Control Simulator\n";
    std::cout << "t(s)   rpm    thr   coolant  inj(ms)  adv  mode\n";

    for (int i = 0; i <= steps; ++i) {
        const double t = i * dt;
        sensors.setThrottle(t < 5.0 ? 0.0 : (t < 20.0 ? 0.6 : 0.2));

        io::SensorData in = sensors.read(engine.state());
        io::ActuatorCommand cmd;
        ecu.step(dt, in, cmd);
        actuators.apply(cmd);
        engine.update(dt, in.throttle, cmd.injectionMs);

        if (i % 100 == 0) {
            std::cout << std::fixed << std::setprecision(1)
                      << std::setw(5) << t << " "
                      << std::setw(6) << in.rpm << " "
                      << std::setw(5) << in.throttle << " "
                      << std::setw(7) << in.coolantTempC << " "
                      << std::setw(8) << cmd.injectionMs << " "
                      << std::setw(5) << cmd.ignitionAdvanceDeg << " "
                      << static_cast<int>(ecu.mode()) << "\n";
        }
    }
    return 0;
}
