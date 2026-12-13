// V5 Optical Sensor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct V5_DeviceOpticalRaw {
    uint16_t clear;
    uint16_t red;
    uint16_t green;
    uint16_t blue;
} V5_DeviceOpticalRaw;

typedef struct V5_DeviceOpticalRgb {
    double red;
    double green;
    double blue;
    double brightness;
} V5_DeviceOpticalRgb;

typedef struct V5_DeviceOpticalGesture {
    uint8_t udata;
    uint8_t ddata;
    uint8_t ldata;
    uint8_t rdata;
    uint8_t gesture_type;
    uint8_t padding;
    uint16_t count;
    uint32_t time;
} V5_DeviceOpticalGesture;

V5_SDK_FUNCTION double vexDeviceOpticalHueGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x528, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceOpticalSatGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x52c, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceOpticalBrightnessGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x530, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceOpticalProximityGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x534, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceOpticalRgbGet(V5_DeviceT device, V5_DeviceOpticalRgb *data) {
    V5_SDK_CALL(0x538, void, (V5_DeviceT, V5_DeviceOpticalRgb *))(device, data);
}

V5_SDK_FUNCTION void vexDeviceOpticalLedPwmSet(V5_DeviceT device, int32_t value) {
    V5_SDK_CALL(0x53c, void, (V5_DeviceT, int32_t))(device, value);
}

V5_SDK_FUNCTION int32_t vexDeviceOpticalLedPwmGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x540, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceOpticalStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x544, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceOpticalRawGet(V5_DeviceT device, V5_DeviceOpticalRaw *data) {
    V5_SDK_CALL(0x548, void, (V5_DeviceT, V5_DeviceOpticalRaw *))(device, data);
}

V5_SDK_FUNCTION void vexDeviceOpticalModeSet(V5_DeviceT device, uint32_t mode) {
    V5_SDK_CALL(0x550, void, (V5_DeviceT, uint32_t))(device, mode);
}

V5_SDK_FUNCTION uint32_t vexDeviceOpticalModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x554, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceOpticalGestureGet(V5_DeviceT device, V5_DeviceOpticalGesture *pData) {
    return V5_SDK_CALL(0x558, uint32_t, (V5_DeviceT, V5_DeviceOpticalGesture *))(device, pData);
}

V5_SDK_FUNCTION void vexDeviceOpticalGestureEnable(V5_DeviceT device) {
    V5_SDK_CALL(0x55c, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceOpticalGestureDisable(V5_DeviceT device) {
    V5_SDK_CALL(0x560, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceOpticalProximityThreshold(V5_DeviceT device, int32_t value) {
    return V5_SDK_CALL(0x564, int32_t, (V5_DeviceT, int32_t))(device, value);
}

V5_SDK_FUNCTION void vexDeviceOpticalIntegrationTimeSet(V5_DeviceT device, double timeMs) {
    V5_SDK_CALL(0xb40, void, (V5_DeviceT, double))(device, timeMs);
}

V5_SDK_FUNCTION double vexDeviceOpticalIntegrationTimeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xb44, double, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
