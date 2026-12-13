// CTE Workcell Arm
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct V5_DeviceArmTipPosition {
    int32_t tip_x;
    int32_t tip_y;
    int32_t tip_z;
    int32_t tip_roll;
    int32_t tip_pitch;
    int32_t tip_yaw;
    int8_t pose;
    uint16_t velocity;
} V5_DeviceArmTipPosition;

V5_SDK_FUNCTION void vexDeviceArmMoveTipCommandLinearAdv(V5_DeviceT device, V5_DeviceArmTipPosition *position, double j6_rotation, uint16_t j6_velocity, bool relative) {
    V5_SDK_CALL(0xb54, void, (V5_DeviceT, V5_DeviceArmTipPosition *, double, uint16_t, bool))(device, position, j6_rotation, j6_velocity, relative);
}

V5_SDK_FUNCTION void vexDeviceArmMoveTipCommandJointAdv(V5_DeviceT device, V5_DeviceArmTipPosition *position, double j6_rotation, uint16_t j6_velocity, bool relative) {
    V5_SDK_CALL(0xb58, void, (V5_DeviceT, V5_DeviceArmTipPosition *, double, uint16_t, bool))(device, position, j6_rotation, j6_velocity, relative);
}

V5_SDK_FUNCTION void vexDeviceArmTipPositionGetAdv(V5_DeviceT device, V5_DeviceArmTipPosition *position) {
    V5_SDK_CALL(0xb5c, void, (V5_DeviceT, V5_DeviceArmTipPosition *))(device, position);
}

V5_SDK_FUNCTION void vexDeviceArmPoseSet(V5_DeviceT device, uint8_t pose, uint16_t velocity) {
    V5_SDK_CALL(0xc30, void, (V5_DeviceT, uint8_t, uint16_t))(device, pose, velocity);
}

V5_SDK_FUNCTION void vexDeviceArmMoveTipCommandLinear(V5_DeviceT device, int32_t x, int32_t y, int32_t z, uint8_t pose, uint16_t velocity, double rotation, uint16_t rot_velocity, bool relative) {
    V5_SDK_CALL(0xc34, void, (V5_DeviceT, int32_t, int32_t, int32_t, uint8_t, uint16_t, double, uint16_t, bool))(device, x, y, z, pose, velocity, rotation, rot_velocity, relative);
}

V5_SDK_FUNCTION void vexDeviceArmMoveTipCommandJoint(V5_DeviceT device, int32_t x, int32_t y, int32_t z, uint8_t pose, uint16_t velocity, double rotation, uint16_t rot_velocity, bool relative) {
    V5_SDK_CALL(0xc38, void, (V5_DeviceT, int32_t, int32_t, int32_t, uint8_t, uint16_t, double, uint16_t, bool))(device, x, y, z, pose, velocity, rotation, rot_velocity, relative);
}

V5_SDK_FUNCTION void vexDeviceArmMoveJointsCommand(V5_DeviceT device, double *positions, uint16_t *velocities, double j6_rotation, uint16_t j6_velocity, double j7_volts, uint16_t j7_timeout, uint16_t j7_i_limit, bool relative) {
    V5_SDK_CALL(0xc3c, void, (V5_DeviceT, double *, uint16_t *, double, uint16_t, double, uint16_t, uint16_t, bool))(device, positions, velocities, j6_rotation, j6_velocity, j7_volts, j7_timeout, j7_i_limit, relative);
}

V5_SDK_FUNCTION void vexDeviceArmSpinJoints(V5_DeviceT device, double *velocities) {
    V5_SDK_CALL(0xc40, void, (V5_DeviceT, double *))(device, velocities);
}

V5_SDK_FUNCTION void vexDeviceArmSetJointPositions(V5_DeviceT device, double *new_positions) {
    V5_SDK_CALL(0xc44, void, (V5_DeviceT, double *))(device, new_positions);
}

V5_SDK_FUNCTION void vexDeviceArmPickUpCommand(V5_DeviceT device) {
    V5_SDK_CALL(0xc48, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmDropCommand(V5_DeviceT device) {
    V5_SDK_CALL(0xc4c, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmMoveVoltsCommand(V5_DeviceT device, double *voltages) {
    V5_SDK_CALL(0xc50, void, (V5_DeviceT, double *))(device, voltages);
}

V5_SDK_FUNCTION void vexDeviceArmFullStop(V5_DeviceT device, uint8_t brakeMode) {
    V5_SDK_CALL(0xc54, void, (V5_DeviceT, uint8_t))(device, brakeMode);
}

V5_SDK_FUNCTION void vexDeviceArmEnableProfiler(V5_DeviceT device, uint8_t enable) {
    V5_SDK_CALL(0xc58, void, (V5_DeviceT, uint8_t))(device, enable);
}

V5_SDK_FUNCTION void vexDeviceArmProfilerVelocitySet(V5_DeviceT device, uint16_t linear_velocity, uint16_t joint_velocity) {
    V5_SDK_CALL(0xc5c, void, (V5_DeviceT, uint16_t, uint16_t))(device, linear_velocity, joint_velocity);
}

V5_SDK_FUNCTION void vexDeviceArmSaveZeroValues(V5_DeviceT device) {
    V5_SDK_CALL(0xc60, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmForceZeroCommand(V5_DeviceT device) {
    V5_SDK_CALL(0xc64, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmClearZeroValues(V5_DeviceT device) {
    V5_SDK_CALL(0xc68, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmBootload(V5_DeviceT device) {
    V5_SDK_CALL(0xc6c, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmTipPositionGet(V5_DeviceT device, int32_t *x, int32_t *y, int32_t *z) {
    V5_SDK_CALL(0xc70, void, (V5_DeviceT, int32_t *, int32_t *, int32_t *))(device, x, y, z);
}

V5_SDK_FUNCTION void vexDeviceArmJointInfoGet(V5_DeviceT device, double *positions, double *velocities, int32_t *currents) {
    V5_SDK_CALL(0xc74, void, (V5_DeviceT, double *, double *, int32_t *))(device, positions, velocities, currents);
}

V5_SDK_FUNCTION double vexDeviceArmJ6PositionGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xc78, double, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceArmBatteryGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xc7c, int32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION int32_t vexDeviceArmServoFlagsGet(V5_DeviceT device, uint32_t servoID) {
    return V5_SDK_CALL(0xc80, int32_t, (V5_DeviceT, uint32_t))(device, servoID);
}

V5_SDK_FUNCTION uint32_t vexDeviceArmStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xc84, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION uint32_t vexDeviceArmDebugGet(V5_DeviceT device, int32_t id) {
    return V5_SDK_CALL(0xc88, uint32_t, (V5_DeviceT, int32_t))(device, id);
}

V5_SDK_FUNCTION void vexDeviceArmJointErrorsGet(V5_DeviceT device, uint8_t *errors) {
    V5_SDK_CALL(0xc8c, void, (V5_DeviceT, uint8_t *))(device, errors);
}

V5_SDK_FUNCTION void vexDeviceArmJ6PositionSet(V5_DeviceT device, int16_t position) {
    V5_SDK_CALL(0xc90, void, (V5_DeviceT, int16_t))(device, position);
}

V5_SDK_FUNCTION void vexDeviceArmStopJointsCommand(V5_DeviceT device, int16_t *brakeModes) {
    V5_SDK_CALL(0xc94, void, (V5_DeviceT, int16_t *))(device, brakeModes);
}

V5_SDK_FUNCTION void vexDeviceArmReboot(V5_DeviceT device) {
    V5_SDK_CALL(0xc98, void, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDeviceArmTipOffsetSet(V5_DeviceT device, int32_t x, int32_t y, int32_t z) {
    V5_SDK_CALL(0xc9c, void, (V5_DeviceT, int32_t, int32_t, int32_t))(device, x, y, z);
}

#ifdef __cplusplus
}
#endif
