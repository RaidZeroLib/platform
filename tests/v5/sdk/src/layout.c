#include <v5/sdk.h>

_Static_assert(sizeof(V5_DeviceType) == 1, "vexDeviceGetStatus fills an array of these");
_Static_assert(sizeof(V5_DeviceLedColor) == 4, "a color is a word");
_Static_assert(sizeof(V5_DeviceMotorPid) == 12, "packed");
_Static_assert(sizeof(V5_DeviceVisionObject) == 13, "packed");
_Static_assert(offsetof(V5_DeviceVisionObject, xoffset) == 3, "packed");
_Static_assert(sizeof(V5_DeviceAiVisionObject) == 18, "packed, with the largest of the union");
_Static_assert(sizeof(V5_DeviceImuAttitude) == 24, "three doubles");
_Static_assert(sizeof(V5_DeviceGpsAttitude) == 72, "nine doubles");
_Static_assert(sizeof(V5_TouchStatus) == 16, "padded");
_Static_assert(sizeof(v5_image) == 12, "packed");
_Static_assert(sizeof(vcodesig) == 16, "the code signature that starts a program");
_Static_assert(sizeof(struct time) == 4, "four bytes");
_Static_assert(sizeof(struct date) == 4, "a year, day and month");

uint32_t systemTime(void) {
    struct time time;
    vexGettime(&time);
    return vexSystemTimeGet() + time.ti_sec;
}
