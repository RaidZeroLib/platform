#include <cstdint>

#include <v5/sdk.h>

extern "C" std::uint32_t systemTime();

int main() {
    V5_DeviceT motor = vexDeviceGetByIndex(0);
    vexDeviceMotorGearingSet(motor, kMotorGearSet_18);
    vexDeviceMotorVoltageSet(motor, 6000);

    V5_DeviceImuAttitude attitude;
    vexDeviceImuAttitudeGet(vexDeviceGetByIndex(1), &attitude);
    vexDisplayPrintf(0, 0, true, "Hello from V5 %lu: %f", static_cast<unsigned long>(systemTime()), attitude.yaw);

    vexTouchUserCallbackSet([](V5_TouchEvent event, std::int32_t x, std::int32_t y) {
        if (event == kTouchEventPress) {
            vexDisplayCircleFill(x, y, 5);
        }
    });

    while (true) {
        vexTasksRun();
    }
}
