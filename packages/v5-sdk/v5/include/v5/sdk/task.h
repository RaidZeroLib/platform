// VEXos Task Scheduler Functions
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Creates an RTOS task
///
/// Derived from <https://github.com/jpearman/vexcode-lvgllib6_X/blob/8ead3dab49665d4c98225d612672be28c7c2a425/src/v5lvgl.c#L17>
V5_SDK_FUNCTION void vexTaskAdd(int (*callback)(void), int interval, const char *label) {
    V5_SDK_CALL(0x028, void, (int (*)(void), int, const char *))(callback, interval, label);
}

/// Gets a tasks's callback function and internal ID.
///
/// Derived from <https://github.com/jpearman/V5_CompetitionTest/blob/efb7214b983d30d5583e39b343161c26d7187766/include/comp_debug.h#L41>
V5_SDK_FUNCTION void *vexTaskGetCallbackAndId(uint32_t index, int *callback_id) {
    return V5_SDK_CALL(0xf80, void *, (uint32_t, int *))(index, callback_id);
}

/// Sets the current task to sleep for the specified amount of time (in milliseconds).
///
/// Derived from <https://github.com/jpearman/vexcode-lvgllib6_X/blob/8ead3dab49665d4c98225d612672be28c7c2a425/src/v5lvgl.c#L18>
V5_SDK_FUNCTION void vexTaskSleep(uint32_t time) {
    V5_SDK_CALL(0x06c, void, (uint32_t))(time);
}

V5_SDK_FUNCTION void vexBackgroundProcessing(void) {
    V5_SDK_CALL(0xf74, void, (void))();
}

/// Ticks the CPU1 Scheduler
///
/// This function is responsible for running VEXos tasks on CPU1. It must be called by
/// the runtime ideally every 2mS to allow for internal OS tasks on the user processor
/// to run. The scheduler is entirely cooperative, so the runtime must ensure that the CPU
/// gets time to regularly execute these tasks.
///
/// VEXos has several background tasks in its scheduler responsible for handling transactions
/// between CPU1 and CPU0, including tasks for handling device reads, serial flushing, USB,
/// and other important operations that must occur in the background alongside user code.
V5_SDK_FUNCTION uint32_t vexTasksRun(void) {
    return V5_SDK_CALL(0x05c, uint32_t, (void))();
}

#ifdef __cplusplus
}
#endif
