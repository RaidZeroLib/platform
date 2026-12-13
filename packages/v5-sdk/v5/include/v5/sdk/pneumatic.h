// CTE Workcell Pneumatics Control
#pragma once

#include <v5/sdk/common.h>
#include <v5/sdk/device.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct V5_DevicePneumaticCtrl {
    uint16_t flags;
    uint8_t m1_pwm;
    uint8_t m2_pwm;
    uint8_t m3_pwm;
    uint8_t m4_pwm;
    uint8_t m1_time;
    uint8_t m2_time;
    uint8_t m3_time;
    uint8_t m4_time;
    uint8_t comp_pwm;
} V5_DevicePneumaticCtrl;

V5_SDK_FUNCTION uint32_t vexDevicePneumaticActuationStatusGet(V5_DeviceT device, uint16_t *ac1, uint16_t *ac2, uint16_t *ac3, uint16_t *ac4) {
    return V5_SDK_CALL(0xc28, uint32_t, (V5_DeviceT, uint16_t *, uint16_t *, uint16_t *, uint16_t *))(device, ac1, ac2, ac3, ac4);
}

V5_SDK_FUNCTION void vexDevicePneumaticCompressorSet(V5_DeviceT device, bool bState) {
    V5_SDK_CALL(0xc08, void, (V5_DeviceT, bool))(device, bState);
}

V5_SDK_FUNCTION void vexDevicePneumaticCtrlSet(V5_DeviceT device, V5_DevicePneumaticCtrl *pCtrl) {
    V5_SDK_CALL(0xc10, void, (V5_DeviceT, V5_DevicePneumaticCtrl *))(device, pCtrl);
}

V5_SDK_FUNCTION void vexDevicePneumaticCylinderPwmSet(V5_DeviceT device, uint32_t id, bool bState, uint8_t pwm) {
    V5_SDK_CALL(0xc20, void, (V5_DeviceT, uint32_t, bool, uint8_t))(device, id, bState, pwm);
}

V5_SDK_FUNCTION void vexDevicePneumaticCylinderSet(V5_DeviceT device, uint32_t id, bool bState) {
    V5_SDK_CALL(0xc0c, void, (V5_DeviceT, uint32_t, bool))(device, id, bState);
}

V5_SDK_FUNCTION uint32_t vexDevicePneumaticPwmGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xc1c, uint32_t, (V5_DeviceT))(device);
}

V5_SDK_FUNCTION void vexDevicePneumaticPwmSet(V5_DeviceT device, uint8_t pwm) {
    V5_SDK_CALL(0xc18, void, (V5_DeviceT, uint8_t))(device, pwm);
}

V5_SDK_FUNCTION uint32_t vexDevicePneumaticStatusGet(V5_DeviceT device) {
    return V5_SDK_CALL(0xc14, uint32_t, (V5_DeviceT))(device);
}

#ifdef __cplusplus
}
#endif
