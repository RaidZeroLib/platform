// V5 Smart Devices
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

/// The max number of internal port indicies that could theoretically exist in VEXos.
///
/// This serves as the upper limit for the number of internal ports that will be added
/// to VEXos and is thus a somewhatsafe value to set as a buffer length for functions
/// such as [`vexDeviceGetStatus`].
#define V5_MAX_DEVICE_PORTS 32

/// A device plugged into a smart port.
typedef void *V5_Device;

/// Handle to an opaque [`V5_Device`].
typedef V5_Device *V5_DeviceT;

typedef enum V5_DeviceType : uint8_t {
    /// No device connected
    kDeviceTypeNoSensor = 0,
    /// V5 Smart Motor
    kDeviceTypeMotorSensor = 2,
    /// Unknown use (possibly unreleased hardware)
    kDeviceTypeLedSensor = 3,
    /// Rotation Sensor
    kDeviceTypeAbsEncSensor = 4,
    /// V5 Motor CR (unknown use)
    kDeviceTypeCrMotorSensor = 5,
    /// Inertial Sensor
    kDeviceTypeImuSensor = 6,
    /// Distance Sensor
    kDeviceTypeDistanceSensor = 7,
    /// Radio
    kDeviceTypeRadioSensor = 8,
    /// Master Controller
    kDeviceTypeTetherSensor = 9,
    /// Brain
    kDeviceTypeBrainSensor = 10,
    /// Vision Sensor
    kDeviceTypeVisionSensor = 11,
    /// ADI
    kDeviceTypeAdiSensor = 12,
    /// Partner Controller
    kDeviceTypeRes1Sensor = 13,
    /// Battery
    kDeviceTypeRes2Sensor = 14,
    /// Solenoid (unknown use)
    kDeviceTypeRes3Sensor = 15,
    /// Optical Sensor
    kDeviceTypeOpticalSensor = 16,
    /// Electromagnet
    kDeviceTypeMagnetSensor = 17,
    /// GPS
    kDeviceTypeGpsSensor = 20,
    /// AI Stereo Camera
    kDeviceTypeAicameraSensor = 26,
    /// CTE Workcell Light Tower
    kDeviceTypeLightTowerSensor = 27,
    /// CTE Workcell Arm
    kDeviceTypeArmDevice = 28,
    /// AI Vision Sensor
    kDeviceTypeAiVisionSensor = 29,
    /// CTE Workcell Pneumatics
    kDeviceTypePneumaticSensor = 30,
    /// V5 Smart Motor (5.5W)
    kDeviceTypeMC55MotorSensor = 31,
    kDeviceTypeBumperSensor = 0x40,
    kDeviceTypeGyroSensor = 0x46,
    kDeviceTypeSonarSensor = 0x47,
    kDeviceTypeGenericSensor = 128,
    /// Generic Serial
    kDeviceTypeGenericSerial = 129,
    /// Unknown use
    kDeviceTypeUndefinedSensor = 255,
} V5_DeviceType;

/// Get the number of device ports currently present on this system.
///
/// As of VEXos 1.1.4, this number is the constant `23`.
V5_SDK_FUNCTION uint32_t vexDevicesGetNumber(void) {
    return V5_SDK_CALL(0x190, uint32_t, (void))();
}

/// Get the number of devices of a specific type plugged into the brain.
V5_SDK_FUNCTION uint32_t vexDevicesGetNumberByType(V5_DeviceType device_type) {
    return V5_SDK_CALL(0x194, uint32_t, (V5_DeviceType))(device_type);
}

/// Get a buffer of all devices on the brain.
V5_SDK_FUNCTION V5_DeviceT vexDevicesGet(void) {
    return V5_SDK_CALL(0x198, V5_DeviceT, (void))();
}

/// Get a handle to a device plugged into the specified port index.
V5_SDK_FUNCTION V5_DeviceT vexDeviceGetByIndex(uint32_t index) {
    return V5_SDK_CALL(0x19c, V5_DeviceT, (uint32_t))(index);
}

/// Get a list of device types plugged into the brain.
///
/// Returns -1 if a null pointer is passed, otherwise the number of devices
/// that were written to the buffer.
///
/// The length of the buffer should be at most [`V5_MAX_DEVICE_PORTS`].
V5_SDK_FUNCTION int32_t vexDeviceGetStatus(V5_DeviceType *devices) {
    return V5_SDK_CALL(0x1a0, int32_t, (V5_DeviceType *))(devices);
}

/// Get the timestamp recorded by a device's internal clock.
V5_SDK_FUNCTION int32_t vexDeviceGetTimestamp(V5_DeviceT device) {
    return V5_SDK_CALL(0x1b0, int32_t, (V5_DeviceT))(device);
}

/// Get the reading of a generic sensor.
///
/// Returns `0` if the device is not considered a generic sensor by VEXos. Note that this
/// function is not a way to read from all kinds of sensor with a single call: for example,
/// distance sensors are not Generic sensors any more than they are motors, so they will
/// return zero.
V5_SDK_FUNCTION int32_t vexDeviceGenericValueGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2a8, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceButtonStateGet(void) {
    return V5_SDK_CALL(0x1b4, uint32_t, (void))();
}

#ifdef __cplusplus
}
#endif
