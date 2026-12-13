// V5 Rotation Sensor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION void vexDeviceAbsEncReset(V5_DeviceT device) {
    V5_SDK_CALL(0x488, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceAbsEncPositionSet(V5_DeviceT device, int32_t position) {
    V5_SDK_CALL(0x48c, void, (V5_DeviceT, int32_t))(device, position);
}

V5_SDK_FUNCTION int32_t vexDeviceAbsEncPositionGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x490, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceAbsEncVelocityGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x494, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceAbsEncAngleGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x498, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceAbsEncReverseFlagSet(V5_DeviceT device, bool value) {
    V5_SDK_CALL(0x49c, void, (V5_DeviceT, bool))(device, value);
}

V5_SDK_FUNCTION bool vexDeviceAbsEncReverseFlagGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x4a0, bool, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceAbsEncStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x4a4, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceAbsEncDataRateSet(V5_DeviceT device, uint32_t rate) {
    V5_SDK_CALL(0x4c0, void, (V5_DeviceT, uint32_t))(device, rate);
}

#ifdef __cplusplus
}
#endif
