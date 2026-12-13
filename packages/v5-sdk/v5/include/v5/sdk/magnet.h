// V5 Workcell Electromagnet
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5_DeviceMagnetDuration : uint8_t {
    kMagnetDurationShort = 0,
    kMagnetDurationMedium = 1,
    kMagnetDurationLong = 2,
    kMagnetDurationExtraLong = 3,
} V5_DeviceMagnetDuration;

V5_SDK_FUNCTION void vexDeviceMagnetPowerSet(V5_DeviceT device, int32_t value, int32_t time) {
    V5_SDK_CALL(0x578, void, (V5_DeviceT, int32_t, int32_t))(device, value, time);
}

V5_SDK_FUNCTION int32_t vexDeviceMagnetPowerGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x57c, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMagnetPickup(V5_DeviceT device, V5_DeviceMagnetDuration duration) {
    V5_SDK_CALL(0x580, void, (V5_DeviceT, V5_DeviceMagnetDuration))(device, duration);
}

V5_SDK_FUNCTION void vexDeviceMagnetDrop(V5_DeviceT device, V5_DeviceMagnetDuration duration) {
    V5_SDK_CALL(0x584, void, (V5_DeviceT, V5_DeviceMagnetDuration))(device, duration);
}

V5_SDK_FUNCTION double vexDeviceMagnetTemperatureGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x588, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMagnetCurrentGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x58c, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceMagnetStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x590, uint32_t, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
