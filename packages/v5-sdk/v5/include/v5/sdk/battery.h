// V5 Smart Battery
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION int32_t vexBatteryVoltageGet(void) {
    return V5_SDK_CALL(0xa00, int32_t, (void))();
}

V5_SDK_FUNCTION int32_t vexBatteryCurrentGet(void) {
    return V5_SDK_CALL(0xa04, int32_t, (void))();
}

V5_SDK_FUNCTION double vexBatteryTemperatureGet(void) {
    return V5_SDK_CALL(0xa08, double, (void))();
}

V5_SDK_FUNCTION double vexBatteryCapacityGet(void) {
    return V5_SDK_CALL(0xa0c, double, (void))();
}

#ifdef __cplusplus
}
#endif
