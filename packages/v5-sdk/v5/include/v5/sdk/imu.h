// V5 Inertial Sensor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __attribute__((packed)) V5_DeviceImuRaw {
    double x;
    double y;
    double z;
    double w;
} V5_DeviceImuRaw;

typedef struct __attribute__((packed)) V5_DeviceImuQuaternion {
    double a;
    double b;
    double c;
    double d;
} V5_DeviceImuQuaternion;

typedef enum V5ImuOrientationMode : uint8_t {
    kImuOrientationZUp = 0x00,
    kImuOrientationZDown = 0x10,
    kImuOrientationXUp = 0x20,
    kImuOrientationXDown = 0x30,
    kImuOrientationYUp = 0x40,
    kImuOrientationYDown = 0x50,
    kImuOrientationAuto = 0x80,
} V5ImuOrientationMode;

typedef struct __attribute__((packed)) V5_DeviceImuAttitude {
    double pitch;
    double roll;
    double yaw;
} V5_DeviceImuAttitude;

/// Calibrates the IMU. This function is non-blocking.
V5_SDK_FUNCTION void vexDeviceImuReset(V5_DeviceT device) {
    V5_SDK_CALL(0x410, void, (V5_DeviceT))(device);
}

/// Returns the yaw-axis rotation of the IMU as an unbounded angle in degrees.
V5_SDK_FUNCTION double vexDeviceImuHeadingGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x414, double, (V5_DeviceT))(device);
}

/// Returns the yaw-axis rotation of the IMU as an angle in degrees bounded 0-360.
V5_SDK_FUNCTION double vexDeviceImuDegreesGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x418, double, (V5_DeviceT))(device);
}

/// Returns quaternion defined by the IMU's rotation.
V5_SDK_FUNCTION void vexDeviceImuQuaternionGet(V5_DeviceT device, V5_DeviceImuQuaternion *data) {
    V5_SDK_CALL(0x41c, void, (V5_DeviceT, V5_DeviceImuQuaternion *))(device, data);
}

/// Returns the 3-axis euler angles of the IMU bounded from -180 to 180 degrees.
V5_SDK_FUNCTION void vexDeviceImuAttitudeGet(V5_DeviceT device, V5_DeviceImuAttitude *data) {
    V5_SDK_CALL(0x420, void, (V5_DeviceT, V5_DeviceImuAttitude *))(device, data);
}

/// Returns the raw gyroscope readings of the IMU in degrees per second,
V5_SDK_FUNCTION void vexDeviceImuRawGyroGet(V5_DeviceT device, V5_DeviceImuRaw *data) {
    V5_SDK_CALL(0x424, void, (V5_DeviceT, V5_DeviceImuRaw *))(device, data);
}

/// Returns the raw accelerometer readings of the IMU in G.
V5_SDK_FUNCTION void vexDeviceImuRawAccelGet(V5_DeviceT device, V5_DeviceImuRaw *data) {
    V5_SDK_CALL(0x428, void, (V5_DeviceT, V5_DeviceImuRaw *))(device, data);
}

/// Returns the IMU's status bits.
V5_SDK_FUNCTION uint32_t vexDeviceImuStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x42c, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceImuModeSet(V5_DeviceT device, uint32_t mode) {
    V5_SDK_CALL(0x438, void, (V5_DeviceT, uint32_t))(device, mode);
}

V5_SDK_FUNCTION uint32_t vexDeviceImuModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x43c, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceImuDataRateSet(V5_DeviceT device, uint32_t rate) {
    V5_SDK_CALL(0x444, void, (V5_DeviceT, uint32_t))(device, rate);
}

#ifdef __cplusplus
}
#endif
