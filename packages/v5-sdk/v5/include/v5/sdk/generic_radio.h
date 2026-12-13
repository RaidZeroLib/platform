// V5 Smart Radio
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION void vexDeviceGenericRadioConnection(V5_DeviceT device, char *link_id, bool type, bool ov) {
    V5_SDK_CALL(0xaa4, void, (V5_DeviceT, char *, bool, bool))(device, link_id, type, ov);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericRadioWriteFree(V5_DeviceT device) {
    return V5_SDK_CALL(0xaac, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericRadioTransmit(V5_DeviceT device, const uint8_t *data, int32_t size) {
    return V5_SDK_CALL(0xab0, int32_t, (V5_DeviceT, const uint8_t *, int32_t))(device, data, size);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericRadioReceiveAvail(V5_DeviceT device) {
    return V5_SDK_CALL(0xabc, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceGenericRadioReceive(V5_DeviceT device, uint8_t *data, int32_t size) {
    return V5_SDK_CALL(0xac0, int32_t, (V5_DeviceT, uint8_t *, int32_t))(device, data, size);
}

V5_SDK_FUNCTION bool vexDeviceGenericRadioLinkStatus(V5_DeviceT device) {
    return V5_SDK_CALL(0xac8, bool, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
