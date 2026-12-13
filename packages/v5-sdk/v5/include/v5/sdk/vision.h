// V5 Vision Sensor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5VisionMode : uint8_t {
    kVisionModeNormal = 0,
    kVisionModeMixed = 1,
    kVisionModeLineDetect = 2,
    kVisionTypeTest = 3,
} V5VisionMode;

typedef enum V5VisionBlockType : uint8_t {
    kVisionTypeNormal = 0,
    kVisionTypeColorCode = 1,
    kVisionTypeLineDetect = 2,
} V5VisionBlockType;

typedef struct __attribute__((packed)) V5_DeviceVisionObject {
    /// block signature
    uint16_t signature;
    /// block type
    V5VisionBlockType type;
    /// left side of block
    uint16_t xoffset;
    /// top of block
    uint16_t yoffset;
    /// width of block
    uint16_t width;
    /// height of block
    uint16_t height;
    /// angle of CC block in 0.1 deg units
    uint16_t angle;
} V5_DeviceVisionObject;

typedef struct __attribute__((packed)) V5_DeviceVisionSignature {
    uint8_t id;
    uint8_t flags;
    uint8_t pad[2];
    float range;
    int32_t uMin;
    int32_t uMax;
    int32_t uMean;
    int32_t vMin;
    int32_t vMax;
    int32_t vMean;
    uint32_t mRgb;
    uint32_t mType;
} V5_DeviceVisionSignature;

typedef enum V5VisionWBMode : uint8_t {
    kVisionWBNormal = 0,
    kVisionWBStart = 1,
    kVisionWBManual = 2,
} V5VisionWBMode;

typedef struct __attribute__((packed)) V5_DeviceVisionRgb {
    uint8_t red;
    uint8_t green;
    uint8_t blue;
    uint8_t brightness;
} V5_DeviceVisionRgb;

typedef enum V5VisionLedMode : uint8_t {
    kVisionLedModeAuto = 0,
    kVisionLedModeManual = 1,
} V5VisionLedMode;

typedef enum V5VisionWifiMode : uint8_t {
    kVisionWifiModeOff = 0,
    kVisionWifiModeOn = 1,
} V5VisionWifiMode;

V5_SDK_FUNCTION void vexDeviceVisionModeSet(V5_DeviceT device, V5VisionMode mode) {
    V5_SDK_CALL(0x398, void, (V5_DeviceT, V5VisionMode))(device, mode);
}

V5_SDK_FUNCTION V5VisionMode vexDeviceVisionModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x39c, V5VisionMode, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceVisionObjectCountGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3a0, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceVisionObjectGet(V5_DeviceT device, uint32_t index, V5_DeviceVisionObject *object) {
    return V5_SDK_CALL(0x3a4, int32_t, (V5_DeviceT, uint32_t, V5_DeviceVisionObject *))(device, index, object);
}

V5_SDK_FUNCTION void vexDeviceVisionSignatureSet(V5_DeviceT device, V5_DeviceVisionSignature *signature) {
    V5_SDK_CALL(0x3a8, void, (V5_DeviceT, V5_DeviceVisionSignature *))(device, signature);
}

V5_SDK_FUNCTION bool vexDeviceVisionSignatureGet(V5_DeviceT device, uint32_t id, V5_DeviceVisionSignature *signature) {
    return V5_SDK_CALL(0x3ac, bool, (V5_DeviceT, uint32_t, V5_DeviceVisionSignature *))(device, id, signature);
}

V5_SDK_FUNCTION void vexDeviceVisionBrightnessSet(V5_DeviceT device, uint8_t percent) {
    V5_SDK_CALL(0x3b0, void, (V5_DeviceT, uint8_t))(device, percent);
}

V5_SDK_FUNCTION uint8_t vexDeviceVisionBrightnessGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3b4, uint8_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceVisionWhiteBalanceModeSet(V5_DeviceT device, V5VisionWBMode mode) {
    V5_SDK_CALL(0x3b8, void, (V5_DeviceT, V5VisionWBMode))(device, mode);
}

V5_SDK_FUNCTION V5VisionWBMode vexDeviceVisionWhiteBalanceModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3bc, V5VisionWBMode, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceVisionWhiteBalanceSet(V5_DeviceT device, V5_DeviceVisionRgb color) {
    V5_SDK_CALL(0x3c0, void, (V5_DeviceT, V5_DeviceVisionRgb))(device, color);
}

V5_SDK_FUNCTION V5_DeviceVisionRgb vexDeviceVisionWhiteBalanceGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3c4, V5_DeviceVisionRgb, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceVisionLedModeSet(V5_DeviceT device, V5VisionLedMode mode) {
    V5_SDK_CALL(0x3c8, void, (V5_DeviceT, V5VisionLedMode))(device, mode);
}

V5_SDK_FUNCTION V5VisionLedMode vexDeviceVisionLedModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3cc, V5VisionLedMode, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceVisionLedBrigntnessSet(V5_DeviceT device, uint8_t percent) {
    V5_SDK_CALL(0x3d0, void, (V5_DeviceT, uint8_t))(device, percent);
}

V5_SDK_FUNCTION uint8_t vexDeviceVisionLedBrigntnessGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3d4, uint8_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceVisionLedColorSet(V5_DeviceT device, V5_DeviceVisionRgb color) {
    V5_SDK_CALL(0x3d8, void, (V5_DeviceT, V5_DeviceVisionRgb))(device, color);
}

V5_SDK_FUNCTION V5_DeviceVisionRgb vexDeviceVisionLedColorGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3dc, V5_DeviceVisionRgb, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceVisionWifiModeSet(V5_DeviceT device, V5VisionWifiMode mode) {
    V5_SDK_CALL(0x3e0, void, (V5_DeviceT, V5VisionWifiMode))(device, mode);
}

V5_SDK_FUNCTION V5VisionWifiMode vexDeviceVisionWifiModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x3e4, V5VisionWifiMode, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
