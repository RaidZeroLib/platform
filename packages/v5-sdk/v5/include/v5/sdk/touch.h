// Brain Screen Touchscreen
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum V5_TouchEvent : uint8_t {
    kTouchEventRelease = 0,
    kTouchEventPress = 1,
    kTouchEventPressAuto = 2,
} V5_TouchEvent;

typedef struct V5_TouchStatus {
    V5_TouchEvent lastEvent;
    int16_t lastXpos;
    int16_t lastYpos;
    int32_t pressCount;
    int32_t releaseCount;
} V5_TouchStatus;

V5_SDK_FUNCTION void vexTouchUserCallbackSet(void (*callback)(V5_TouchEvent, int32_t, int32_t)) {
    V5_SDK_CALL(0x960, void, (void (*)(V5_TouchEvent, int32_t, int32_t)))(callback);
}

V5_SDK_FUNCTION bool vexTouchDataGet(V5_TouchStatus *status) {
    return V5_SDK_CALL(0x964, bool, (V5_TouchStatus *))(status);
}

#ifdef __cplusplus
}
#endif
