// Tests unitaires VLX-16S — sans framework externe, exécutés via CTest.
#include "vlx16s/vlx16s.hpp"

#include <cassert>
#include <cmath>
#include <iostream>

namespace {

bool near(double a, double b, double eps = 1e-9) { return std::fabs(a - b) <= eps; }

void testIdle() {
    vlx::core::ECU ecu;
    vlx::io::SensorData in;
    in.rpm = 850.0;
    in.throttle = 0.0;
    in.coolantTempC = 90.0;
    vlx::io::ActuatorCommand out;
    ecu.step(0.01, in, out);
    assert(ecu.mode() == vlx::core::EcuMode::Idle);
    assert(near(out.injectionMs, 1.8));
    assert(!out.fanOn);
}

void testRevLimitCutsInjection() {
    vlx::core::ECU ecu;
    vlx::io::SensorData in;
    in.rpm = 7500.0;
    in.throttle = 1.0;
    in.coolantTempC = 90.0;
    vlx::io::ActuatorCommand out;
    ecu.step(0.01, in, out);
    assert(ecu.mode() == vlx::core::EcuMode::RevLimit);
    assert(near(out.injectionMs, 0.0));
}

void testOverheatLimpHome() {
    vlx::core::ECU ecu;
    vlx::io::SensorData in;
    in.rpm = 3000.0;
    in.throttle = 0.8;
    in.coolantTempC = 115.0;
    vlx::io::ActuatorCommand out;
    ecu.step(0.01, in, out);
    assert(ecu.mode() == vlx::core::EcuMode::LimpHome);
    assert(out.injectionMs <= 4.0);
    assert(out.fanOn);
}

void testNormalIgnitionClamp() {
    vlx::core::ECU ecu;
    vlx::io::SensorData in;
    in.rpm = 4000.0;
    in.throttle = 0.5;
    in.coolantTempC = 90.0;
    vlx::io::ActuatorCommand out;
    ecu.step(0.01, in, out);
    assert(ecu.mode() == vlx::core::EcuMode::Normal);
    assert(out.ignitionAdvanceDeg >= 5.0 && out.ignitionAdvanceDeg <= 40.0);
    assert(out.injectionMs > 0.0);
}

void testEngineBounds() {
    vlx::core::Engine engine;
    for (int i = 0; i < 10000; ++i) engine.update(0.01, 1.0, 12.0);
    assert(engine.state().rpm <= 8000.0);
    assert(engine.state().load >= 0.0 && engine.state().load <= 1.0);
    for (int i = 0; i < 10000; ++i) engine.update(0.01, 0.0, 0.0);
    assert(engine.state().rpm >= 600.0);
}

void testSensorsAndActuators() {
    vlx::core::Engine engine;
    vlx::io::Sensors sensors;
    sensors.setThrottle(0.42);
    const vlx::io::SensorData d = sensors.read(engine.state());
    assert(near(d.throttle, 0.42));
    assert(near(d.rpm, engine.state().rpm));

    vlx::io::Actuators actuators;
    vlx::io::ActuatorCommand cmd;
    cmd.injectionMs = 3.3;
    actuators.apply(cmd);
    assert(near(actuators.last().injectionMs, 3.3));
}

} // namespace

int main() {
    testIdle();
    testRevLimitCutsInjection();
    testOverheatLimpHome();
    testNormalIgnitionClamp();
    testEngineBounds();
    testSensorsAndActuators();
    std::cout << "VLX-16S : tous les tests passent.\n";
    return 0;
}
