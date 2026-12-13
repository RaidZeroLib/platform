// ADI Devices
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5_AdiPortConfiguration : uint8_t {
    kAdiPortTypeAnalogIn = 0,
    kAdiPortTypeAnalogOut = 1,
    kAdiPortTypeDigitalIn = 2,
    kAdiPortTypeDigitalOut = 3,
    kAdiPortTypeSmartButton = 4,
    kAdiPortTypeSmartPot = 5,
    kAdiPortTypeLegacyButton = 6,
    kAdiPortTypeLegacyPotentiometer = 7,
    kAdiPortTypeLegacyLineSensor = 8,
    kAdiPortTypeLegacyLightSensor = 9,
    kAdiPortTypeLegacyGyro = 10,
    kAdiPortTypeLegacyAccelerometer = 11,
    kAdiPortTypeLegacyServo = 12,
    kAdiPortTypeLegacyPwm = 13,
    kAdiPortTypeQuadEncoder = 14,
    kAdiPortTypeSonar = 15,
    kAdiPortTypeLegacyPwmSlew = 16,
    kAdiPortTypeUndefined = 255,
} V5_AdiPortConfiguration;

typedef enum V5_DeviceBumperState : uint8_t {
    kBumperReleased = 0,
    kBumperPressed = 1,
} V5_DeviceBumperState;

V5_SDK_FUNCTION void vexDeviceAdiPortConfigSet(V5_DeviceT device, uint32_t port, V5_AdiPortConfiguration config) {
    V5_SDK_CALL(0x208, void, (V5_DeviceT, uint32_t, V5_AdiPortConfiguration))(device, port, config);
}

V5_SDK_FUNCTION V5_AdiPortConfiguration vexDeviceAdiPortConfigGet(V5_DeviceT device, uint32_t port) {
    return V5_SDK_CALL(0x20c, V5_AdiPortConfiguration, (V5_DeviceT, uint32_t))(device, port);
}

V5_SDK_FUNCTION void vexDeviceAdiValueSet(V5_DeviceT device, uint32_t port, int32_t value) {
    V5_SDK_CALL(0x210, void, (V5_DeviceT, uint32_t, int32_t))(device, port, value);
}

V5_SDK_FUNCTION int32_t vexDeviceAdiValueGet(V5_DeviceT device, uint32_t port) {
    return V5_SDK_CALL(0x214, int32_t, (V5_DeviceT, uint32_t))(device, port);
}

/// <Derived from <https://github.com/purduesigbots/pros/blob/89a7417352fbbc86420325afe410861e2210743c/src/devices/vdml_ext_adi.c#L40>
V5_SDK_FUNCTION int32_t vexDeviceAdiAddrLedSet(V5_DeviceT device, uint32_t port, uint32_t *pData, uint32_t nOffset, uint32_t nLength, uint32_t options) {
    return V5_SDK_CALL(0x21c, int32_t, (V5_DeviceT, uint32_t, uint32_t *, uint32_t, uint32_t, uint32_t))(device, port, pData, nOffset, nLength, options);
}

V5_SDK_FUNCTION V5_DeviceBumperState vexDeviceBumperGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x230, V5_DeviceBumperState, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceGyroReset(V5_DeviceT device) {
    V5_SDK_CALL(0x258, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceGyroHeadingGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x25c, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceGyroDegreesGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x260, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceSonarValueGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x280, int32_t, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
