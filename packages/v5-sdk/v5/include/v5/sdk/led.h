// V5 LED
//
// This device is not sold by VEX and only exists as development hardware.
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5_DeviceLedColor : uint32_t {
    kLedColorBlack = 0,
    kLedColorRed = 0xFF0000,
    kLedColorGreen = 0x00FF00,
    kLedColorBlue = 0x0000FF,
    kLedColorYellow = 0xFFFF00,
    kLedColorCyan = 0x00FFFF,
    kLedColorMagenta = 0xFF00FF,
    kLedColorWhite = 0xFFFFFF,
} V5_DeviceLedColor;

V5_SDK_FUNCTION void vexDeviceLedSet(V5_DeviceT device, V5_DeviceLedColor value) {
    V5_SDK_CALL(0x1e0, void, (V5_DeviceT, V5_DeviceLedColor))(device, value);
}

V5_SDK_FUNCTION void vexDeviceLedRgbSet(V5_DeviceT device, uint32_t color) {
    V5_SDK_CALL(0x1e4, void, (V5_DeviceT, uint32_t))(device, color);
}

V5_SDK_FUNCTION V5_DeviceLedColor vexDeviceLedGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x1e8, V5_DeviceLedColor, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceLedRgbGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x1ec, uint32_t, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
