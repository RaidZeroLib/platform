// V5 Smart Motor
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5MotorBrakeMode : uint8_t {
    kV5MotorBrakeModeCoast = 0,
    kV5MotorBrakeModeBrake = 1,
    kV5MotorBrakeModeHold = 2,
} V5MotorBrakeMode;

typedef enum V5MotorControlMode : uint8_t {
    kMotorControlModeOFF = 0,
    kMotorControlModeBRAKE = 1,
    kMotorControlModeHOLD = 2,
    kMotorControlModeSERVO = 3,
    kMotorControlModePROFILE = 4,
    kMotorControlModeVELOCITY = 5,
    kMotorControlModeUNDEFINED = 6,
} V5MotorControlMode;

typedef enum V5MotorEncoderUnits : uint8_t {
    kMotorEncoderDegrees = 0,
    kMotorEncoderRotations = 1,
    kMotorEncoderCounts = 2,
} V5MotorEncoderUnits;

typedef enum V5MotorGearset : uint8_t {
    kMotorGearSet_36 = 0,
    kMotorGearSet_18 = 1,
    kMotorGearSet_06 = 2,
} V5MotorGearset;

typedef struct __attribute__((packed)) V5_DeviceMotorPid {
    uint8_t kf;
    uint8_t kp;
    uint8_t ki;
    uint8_t kd;
    uint8_t filter;
    uint8_t pad1;
    uint16_t limit;
    uint8_t threshold;
    uint8_t loopspeed;
    uint8_t pad2[2];
} V5_DeviceMotorPid;

V5_SDK_FUNCTION void vexDeviceMotorVelocitySet(V5_DeviceT device, int32_t velocity) {
    V5_SDK_CALL(0x2d0, void, (V5_DeviceT, int32_t))(device, velocity);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorVelocityGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2d4, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMotorActualVelocityGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2d8, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorDirectionGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2dc, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorModeSet(V5_DeviceT device, V5MotorControlMode mode) {
    V5_SDK_CALL(0x2e0, void, (V5_DeviceT, V5MotorControlMode))(device, mode);
}

V5_SDK_FUNCTION V5MotorControlMode vexDeviceMotorModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2e4, V5MotorControlMode, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorPwmSet(V5_DeviceT device, int32_t pwm) {
    V5_SDK_CALL(0x2e8, void, (V5_DeviceT, int32_t))(device, pwm);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorPwmGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2ec, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorCurrentLimitSet(V5_DeviceT device, int32_t limit) {
    V5_SDK_CALL(0x2f0, void, (V5_DeviceT, int32_t))(device, limit);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorCurrentLimitGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2f4, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorCurrentGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2f8, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMotorPowerGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x2fc, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMotorTorqueGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x300, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMotorEfficiencyGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x304, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMotorTemperatureGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x308, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION bool vexDeviceMotorOverTempFlagGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x30c, bool, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION bool vexDeviceMotorCurrentLimitFlagGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x310, bool, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION bool vexDeviceMotorZeroVelocityFlagGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x314, bool, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION bool vexDeviceMotorZeroPositionFlagGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x318, bool, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorReverseFlagSet(V5_DeviceT device, bool reverse) {
    V5_SDK_CALL(0x31c, void, (V5_DeviceT, bool))(device, reverse);
}

V5_SDK_FUNCTION bool vexDeviceMotorReverseFlagGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x320, bool, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorEncoderUnitsSet(V5_DeviceT device, V5MotorEncoderUnits units) {
    V5_SDK_CALL(0x324, void, (V5_DeviceT, V5MotorEncoderUnits))(device, units);
}

V5_SDK_FUNCTION V5MotorEncoderUnits vexDeviceMotorEncoderUnitsGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x328, V5MotorEncoderUnits, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorBrakeModeSet(V5_DeviceT device, V5MotorBrakeMode mode) {
    V5_SDK_CALL(0x32c, void, (V5_DeviceT, V5MotorBrakeMode))(device, mode);
}

V5_SDK_FUNCTION V5MotorBrakeMode vexDeviceMotorBrakeModeGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x330, V5MotorBrakeMode, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorPositionSet(V5_DeviceT device, double position) {
    V5_SDK_CALL(0x334, void, (V5_DeviceT, double))(device, position);
}

V5_SDK_FUNCTION double vexDeviceMotorPositionGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x338, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorPositionRawGet(V5_DeviceT device, uint32_t *timestamp) {
    return V5_SDK_CALL(0x33c, int32_t, (V5_DeviceT, uint32_t *))(device, timestamp);
}

V5_SDK_FUNCTION void vexDeviceMotorPositionReset(V5_DeviceT device) {
    V5_SDK_CALL(0x340, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION double vexDeviceMotorTargetGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x344, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorServoTargetSet(V5_DeviceT device, double position) {
    V5_SDK_CALL(0x348, void, (V5_DeviceT, double))(device, position);
}

V5_SDK_FUNCTION void vexDeviceMotorAbsoluteTargetSet(V5_DeviceT device, double position, int32_t veloctiy) {
    V5_SDK_CALL(0x34c, void, (V5_DeviceT, double, int32_t))(device, position, veloctiy);
}

V5_SDK_FUNCTION void vexDeviceMotorRelativeTargetSet(V5_DeviceT device, double position, int32_t velocity) {
    V5_SDK_CALL(0x350, void, (V5_DeviceT, double, int32_t))(device, position, velocity);
}

V5_SDK_FUNCTION uint32_t vexDeviceMotorFaultsGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x354, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceMotorFlagsGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x358, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorVoltageSet(V5_DeviceT device, int32_t voltage) {
    V5_SDK_CALL(0x35c, void, (V5_DeviceT, int32_t))(device, voltage);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorVoltageGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x360, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorGearingSet(V5_DeviceT device, V5MotorGearset gearset) {
    V5_SDK_CALL(0x364, void, (V5_DeviceT, V5MotorGearset))(device, gearset);
}

V5_SDK_FUNCTION V5MotorGearset vexDeviceMotorGearingGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x368, V5MotorGearset, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorVoltageLimitSet(V5_DeviceT device, int32_t limit) {
    V5_SDK_CALL(0x36c, void, (V5_DeviceT, int32_t))(device, limit);
}

V5_SDK_FUNCTION int32_t vexDeviceMotorVoltageLimitGet(V5_DeviceT device) {
    return V5_SDK_CALL(0x370, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceMotorVelocityUpdate(V5_DeviceT device, int32_t velocity) {
    V5_SDK_CALL(0x374, void, (V5_DeviceT, int32_t))(device, velocity);
}

V5_SDK_FUNCTION void vexDeviceMotorPositionPidSet(V5_DeviceT device, V5_DeviceMotorPid *pid) {
    V5_SDK_CALL(0x378, void, (V5_DeviceT, V5_DeviceMotorPid *))(device, pid);
}

V5_SDK_FUNCTION void vexDeviceMotorVelocityPidSet(V5_DeviceT device, V5_DeviceMotorPid *pid) {
    V5_SDK_CALL(0x37c, void, (V5_DeviceT, V5_DeviceMotorPid *))(device, pid);
}

V5_SDK_FUNCTION void vexDeviceMotorExternalProfileSet(V5_DeviceT device, double position, int32_t velocity) {
    V5_SDK_CALL(0x380, void, (V5_DeviceT, double, int32_t))(device, position, velocity);
}

#ifdef __cplusplus
}
#endif
