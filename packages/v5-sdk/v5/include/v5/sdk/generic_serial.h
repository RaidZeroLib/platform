// Smart Port Generic Serial Communication
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION void vexDeviceGenericSerialEnable(V5_DeviceT device, int32_t options) {
    V5_SDK_CALL(0xa50, void, (V5_DeviceT, int32_t))(device, options);
}

V5_SDK_FUNCTION void vexDeviceGenericSerialBaudrate(V5_DeviceT device, int32_t baudrate) {
    V5_SDK_CALL(0xa54, void, (V5_DeviceT, int32_t))(device, baudrate);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialWriteChar(V5_DeviceT device, uint8_t c) {
    return V5_SDK_CALL(0xa58, int32_t, (V5_DeviceT, uint8_t))(device, c);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialWriteFree(V5_DeviceT device) {
    return V5_SDK_CALL(0xa5c, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialTransmit(V5_DeviceT device, const uint8_t *buffer, int32_t length) {
    return V5_SDK_CALL(0xa60, int32_t, (V5_DeviceT, const uint8_t *, int32_t))(device, buffer, length);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialReadChar(V5_DeviceT device) {
    return V5_SDK_CALL(0xa64, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialPeekChar(V5_DeviceT device) {
    return V5_SDK_CALL(0xa68, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialReceiveAvail(V5_DeviceT device) {
    return V5_SDK_CALL(0xa6c, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericSerialReceive(V5_DeviceT device, uint8_t *buffer, int32_t length) {
    return V5_SDK_CALL(0xa70, int32_t, (V5_DeviceT, uint8_t *, int32_t))(device, buffer, length);
}

V5_SDK_FUNCTION void vexDeviceGenericSerialFlush(V5_DeviceT device) {
    V5_SDK_CALL(0xa74, void, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
