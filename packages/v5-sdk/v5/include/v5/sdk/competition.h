// Competition Control
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

V5_SDK_FUNCTION uint32_t vexCompetitionStatus(void) {
    return V5_SDK_CALL(0x9d8, uint32_t, (void))();
}

V5_SDK_FUNCTION void vexCompetitionControl(uint32_t data) {
    V5_SDK_CALL(0x9dc, void, (uint32_t))(data);
}

#ifdef __cplusplus
}
#endif
