// V5 Controller
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5_ControllerId : uint8_t {
    kControllerMaster = 0,
    kControllerPartner = 1,
} V5_ControllerId;

typedef enum V5_ControllerStatus : uint8_t {
    kV5ControllerOffline = 0,
    kV5ControllerTethered = 1,
    kV5ControllerVexnet = 2,
} V5_ControllerStatus;

typedef enum V5_ControllerIndex : uint8_t {
    AnaLeftX = 0,
    AnaLeftY = 1,
    AnaRightX = 2,
    AnaRightY = 3,
    AnaSpare1 = 4,
    AnaSpare2 = 5,
    Button5U = 6,
    Button5D = 7,
    Button6U = 8,
    Button6D = 9,
    Button7U = 10,
    Button7D = 11,
    Button7L = 12,
    Button7R = 13,
    Button8U = 14,
    Button8D = 15,
    Button8L = 16,
    Button8R = 17,
    ButtonSEL = 18,
    BatteryLevel = 19,
    ButtonAll = 20,
    Flags = 21,
    BatteryCapacity = 22,
    Axis1 = AnaRightX,
    Axis2 = AnaRightY,
    Axis3 = AnaLeftY,
    Axis4 = AnaLeftX,
    ButtonL1 = Button5U,
    ButtonL2 = Button5D,
    ButtonR1 = Button6U,
    ButtonR2 = Button6D,
    ButtonUp = Button7U,
    ButtonDown = Button7D,
    ButtonLeft = Button7L,
    ButtonRight = Button7R,
    ButtonX = Button8U,
    ButtonB = Button8D,
    ButtonY = Button8L,
    ButtonA = Button8R,
} V5_ControllerIndex;

/// Get the value of a controller's data channel.
V5_SDK_FUNCTION int32_t vexControllerGet(V5_ControllerId id, V5_ControllerIndex index) {
    return V5_SDK_CALL(0x1a4, int32_t, (V5_ControllerId, V5_ControllerIndex))(id, index);
}

/// Returns `1` if the controller on the given ID is connected, or `0` if not.
V5_SDK_FUNCTION V5_ControllerStatus vexControllerConnectionStatusGet(V5_ControllerId id) {
    return V5_SDK_CALL(0x1a8, V5_ControllerStatus, (V5_ControllerId))(id);
}

V5_SDK_FUNCTION bool vexControllerTextSet(V5_ControllerId id, uint32_t line, uint32_t col, const char *buf) {
    return V5_SDK_CALL(0x1ac, bool, (V5_ControllerId, uint32_t, uint32_t, const char *))(id, line, col, buf);
}

#ifdef __cplusplus
}
#endif
