// V5 Distance Sensor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION uint32_t vexDeviceDistanceDistanceGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x500, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceDistanceConfidenceGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x504, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceDistanceStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x508, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceDistanceObjectSizeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x518, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceDistanceObjectVelocityGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x51c, double, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
