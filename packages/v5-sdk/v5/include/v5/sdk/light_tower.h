// CTE Workcell Signal Tower
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION void vexDeviceLightTowerBlinkSet(V5_DeviceT device, uint8_t select, uint8_t mask, int32_t onTime, int32_t offTime) {
    V5_SDK_CALL(0x5b8, void, (V5_DeviceT, uint8_t, uint8_t, int32_t, int32_t))(device, select, mask, onTime, offTime);
}

V5_SDK_FUNCTION void vexDeviceLightTowerColorSet(V5_DeviceT device, uint32_t color_id, uint32_t value) {
    V5_SDK_CALL(0x5a4, void, (V5_DeviceT, uint32_t, uint32_t))(device, color_id, value);
}

V5_SDK_FUNCTION uint32_t vexDeviceLightTowerRgbGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5a8, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceLightTowerRgbSet(V5_DeviceT device, uint32_t rgb_value, uint32_t xyw_value) {
    V5_SDK_CALL(0x5a0, void, (V5_DeviceT, uint32_t, uint32_t))(device, rgb_value, xyw_value);
}

V5_SDK_FUNCTION uint32_t vexDeviceLightTowerStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5b0, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceLightTowerDebugGet(V5_DeviceT device, int32_t id) {
    return V5_SDK_CALL(0x5b4, uint32_t, (V5_DeviceT, int32_t))(device, id);
}

V5_SDK_FUNCTION uint32_t vexDeviceLightTowerXywGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5ac, uint32_t, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
