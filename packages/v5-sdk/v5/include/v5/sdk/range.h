// Rangefinder/Lidar Sensor
//
// This sensor is not sold by VEX.
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Rangefinder/Lidar - actual API to be determined
V5_SDK_FUNCTION int32_t vexDeviceRangeValueGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x4d8, int32_t, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
