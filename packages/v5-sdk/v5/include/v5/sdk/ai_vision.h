// V5 AI Vision Sensor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __attribute__((packed)) V5_DeviceAiVisionColor {
    uint8_t id;
    uint8_t red;
    uint8_t grn;
    uint8_t blu;
    float hangle;
    float hdsat;
    uint32_t reserved;
} V5_DeviceAiVisionColor;

/// Color Detection Data
typedef struct V5_DeviceAiVisionColorData {
    /// left side of object
    uint16_t xoffset;
    /// top of object
    uint16_t yoffset;
    /// width of object
    uint16_t width;
    /// height of object
    uint16_t height;
    /// angle of CC object in 0.1 deg units
    uint16_t angle;
} V5_DeviceAiVisionColorData;

/// Apriltag coordinate data
typedef struct V5_DeviceAiVisionTagData {
    int16_t x0;
    int16_t y0;
    int16_t x1;
    int16_t y1;
    int16_t x2;
    int16_t y2;
    int16_t x3;
    int16_t y3;
} V5_DeviceAiVisionTagData;

/// AI Model Data
typedef struct V5_DeviceAiVisionModelData {
    /// left side of object
    uint16_t xoffset;
    /// top of object
    uint16_t yoffset;
    /// width of object
    uint16_t width;
    /// height of object
    uint16_t height;
    /// confidence score
    uint16_t score;
} V5_DeviceAiVisionModelData;

typedef union V5_DeviceAiVisionObjectData {
    V5_DeviceAiVisionColorData color;
    V5_DeviceAiVisionTagData tag;
    V5_DeviceAiVisionModelData model;
} V5_DeviceAiVisionObjectData;

typedef struct __attribute__((packed)) V5_DeviceAiVisionObject {
    uint8_t id;
    uint8_t type;
    V5_DeviceAiVisionObjectData object;
} V5_DeviceAiVisionObject;

typedef struct __attribute__((packed)) V5_DeviceAiVisionCode {
    uint8_t id;
    uint8_t len;
    int16_t c1;
    int16_t c2;
    int16_t c3;
    int16_t c4;
    int16_t c5;
    int16_t c6;
    int16_t c7;
} V5_DeviceAiVisionCode;

V5_SDK_FUNCTION int32_t vexDeviceAiVisionClassNameGet(V5_DeviceT device, int32_t id, uint8_t *pName) {
    return V5_SDK_CALL(0xcd4, int32_t, (V5_DeviceT, int32_t, uint8_t *))(device, id, pName);
}

V5_SDK_FUNCTION bool vexDeviceAiVisionCodeGet(V5_DeviceT device, uint32_t id, V5_DeviceAiVisionCode *pCode) {
    return V5_SDK_CALL(0xcc4, bool, (V5_DeviceT, uint32_t, V5_DeviceAiVisionCode *))(device, id, pCode);
}

V5_SDK_FUNCTION void vexDeviceAiVisionCodeSet(V5_DeviceT device, V5_DeviceAiVisionCode *pCode) {
    V5_SDK_CALL(0xcc0, void, (V5_DeviceT, V5_DeviceAiVisionCode *))(device, pCode);
}

V5_SDK_FUNCTION bool vexDeviceAiVisionColorGet(V5_DeviceT device, uint32_t id, V5_DeviceAiVisionColor *pColor) {
    return V5_SDK_CALL(0xcbc, bool, (V5_DeviceT, uint32_t, V5_DeviceAiVisionColor *))(device, id, pColor);
}

V5_SDK_FUNCTION void vexDeviceAiVisionColorSet(V5_DeviceT device, V5_DeviceAiVisionColor *pColor) {
    V5_SDK_CALL(0xcb8, void, (V5_DeviceT, V5_DeviceAiVisionColor *))(device, pColor);
}

V5_SDK_FUNCTION uint32_t vexDeviceAiVisionModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xcac, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceAiVisionModeSet(V5_DeviceT device, uint32_t mode) {
    V5_SDK_CALL(0xca8, void, (V5_DeviceT, uint32_t))(device, mode);
}

V5_SDK_FUNCTION int32_t vexDeviceAiVisionObjectCountGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xcb0, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceAiVisionObjectGet(V5_DeviceT device, uint32_t indexObj, V5_DeviceAiVisionObject *pObject) {
    return V5_SDK_CALL(0xcb4, int32_t, (V5_DeviceT, uint32_t, V5_DeviceAiVisionObject *))(device, indexObj, pObject);
}

V5_SDK_FUNCTION void vexDeviceAiVisionSensorSet(V5_DeviceT device, double brightness, double contrast) {
    V5_SDK_CALL(0xcd8, void, (V5_DeviceT, double, double))(device, brightness, contrast);
}

V5_SDK_FUNCTION uint32_t vexDeviceAiVisionStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xcc8, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceAiVisionTemperatureGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xccc, double, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
