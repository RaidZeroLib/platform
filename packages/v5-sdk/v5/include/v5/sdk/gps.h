// V5 GPS
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct __attribute__((packed)) V5_DeviceGpsRaw {
    double x;
    double y;
    double z;
    double w;
} V5_DeviceGpsRaw;

typedef struct __attribute__((packed)) V5_DeviceGpsAttitude {
    double pitch;
    double roll;
    double yaw;
    double position_x;
    double position_y;
    double position_z;
    double az;
    double el;
    double rot;
} V5_DeviceGpsAttitude;

typedef struct __attribute__((packed)) V5_DeviceGpsQuaternion {
    double x;
    double y;
    double z;
    double w;
} V5_DeviceGpsQuaternion;

V5_SDK_FUNCTION void vexDeviceGpsReset(V5_DeviceT device) {
    V5_SDK_CALL(0x5c8, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceGpsHeadingGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5cc, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceGpsDegreesGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5d0, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceGpsQuaternionGet(V5_DeviceT device, V5_DeviceGpsQuaternion *data) {
    V5_SDK_CALL(0x5d4, void, (V5_DeviceT, V5_DeviceGpsQuaternion *))(device, data);
}

V5_SDK_FUNCTION void vexDeviceGpsAttitudeGet(V5_DeviceT device, V5_DeviceGpsAttitude *data, bool bRaw) {
    V5_SDK_CALL(0x5d8, void, (V5_DeviceT, V5_DeviceGpsAttitude *, bool))(device, data, bRaw);
}

V5_SDK_FUNCTION void vexDeviceGpsRawGyroGet(V5_DeviceT device, V5_DeviceGpsRaw *data) {
    V5_SDK_CALL(0x5dc, void, (V5_DeviceT, V5_DeviceGpsRaw *))(device, data);
}

V5_SDK_FUNCTION void vexDeviceGpsRawAccelGet(V5_DeviceT device, V5_DeviceGpsRaw *data) {
    V5_SDK_CALL(0x5e0, void, (V5_DeviceT, V5_DeviceGpsRaw *))(device, data);
}

V5_SDK_FUNCTION uint32_t vexDeviceGpsStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5e4, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceGpsModeSet(V5_DeviceT device, uint32_t mode) {
    V5_SDK_CALL(0x5f0, void, (V5_DeviceT, uint32_t))(device, mode);
}

V5_SDK_FUNCTION uint32_t vexDeviceGpsModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x5f4, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceGpsDataRateSet(V5_DeviceT device, uint32_t rate) {
    V5_SDK_CALL(0x5f8, void, (V5_DeviceT, uint32_t))(device, rate);
}

V5_SDK_FUNCTION void vexDeviceGpsOriginSet(V5_DeviceT device, double ox, double oy) {
    V5_SDK_CALL(0x5fc, void, (V5_DeviceT, double, double))(device, ox, oy);
}

V5_SDK_FUNCTION void vexDeviceGpsOriginGet(V5_DeviceT device, double *ox, double *oy) {
    V5_SDK_CALL(0x600, void, (V5_DeviceT, double *, double *))(device, ox, oy);
}

V5_SDK_FUNCTION void vexDeviceGpsRotationSet(V5_DeviceT device, double value) {
    V5_SDK_CALL(0x604, void, (V5_DeviceT, double))(device, value);
}

V5_SDK_FUNCTION double vexDeviceGpsRotationGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x608, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceGpsInitialPositionSet(V5_DeviceT device, double initial_x, double initial_y, double initial_rotation) {
    V5_SDK_CALL(0x60c, void, (V5_DeviceT, double, double, double))(device, initial_x, initial_y, initial_rotation);
}

V5_SDK_FUNCTION double vexDeviceGpsErrorGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x614, double, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
