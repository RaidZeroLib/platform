// VEXos System Functions
#pragma once

#include <v5/sdk/common.h>

#ifdef __cplusplus
extern "C" {
#endif

/// Code Signature
///
/// The first 16 bytes of a user code binary should contain the user code
/// signature.  For simple user code programs this will be created by the
/// startup code in the runtime library, certain types of user code,
/// for example a virtual machine, may override the default settings to cause
/// the V5 system code to enable custom functionality yet TBD.
typedef struct __attribute__((packed)) vcodesig {
    /// Magic, must be 'VXV5' 0x35565856 le
    uint32_t magic;
    /// Program type
    uint32_t type;
    /// Program originator
    uint32_t owner;
    /// Program options
    uint32_t options;
} vcodesig;

#define V5_SIG_MAGIC 0x35585658

#define EX_SIG_MAGIC 0x45585658

#define V5_SIG_TYPE_USER 0

#define V5_SIG_OWNER_SYS 0

#define V5_SIG_OWNER_VEX 1

#define V5_SIG_OWNER_PARTNER 2

#define V5_SIG_OPTIONS_NONE 0

/// Invert default graphics colors
#define V5_SIG_OPTIONS_INDG 1 << 0

/// Kill threads when main exits
#define V5_SIG_OPTIONS_EXIT 1 << 1

/// Invert graphics based on theme
#define V5_SIG_OPTIONS_THDG 1 << 2

struct time {
    /// Hours
    uint8_t ti_hour;
    /// Minutes
    uint8_t ti_min;
    /// Seconds
    uint8_t ti_sec;
    /// Hundredths of seconds
    uint8_t ti_hund;
};

struct date {
    /// Year - 1980
    uint16_t da_year;
    /// Day of the month
    uint8_t da_day;
    /// Month (1 = Jan)
    uint8_t da_mon;
};

V5_SDK_FUNCTION bool vexScratchMemoryLock(void) {
    return V5_SDK_CALL(0x998, bool, (void))();
}

V5_SDK_FUNCTION void vexScratchMemoryUnlock(void) {
    V5_SDK_CALL(0x99c, void, (void))();
}

/// Returns the time since program start with millisecond precision.
V5_SDK_FUNCTION uint32_t vexSystemTimeGet(void) {
    return V5_SDK_CALL(0x118, uint32_t, (void))();
}

V5_SDK_FUNCTION void vexGettime(struct time *time) {
    V5_SDK_CALL(0x11c, void, (struct time *))(time);
}

V5_SDK_FUNCTION void vexGetdate(struct date *date) {
    V5_SDK_CALL(0x120, void, (struct date *))(date);
}

V5_SDK_FUNCTION void vexSystemMemoryDump(void) {
    V5_SDK_CALL(0x124, void, (void))();
}

V5_SDK_FUNCTION void vexSystemDigitalIO(uint32_t pin, uint32_t value) {
    V5_SDK_CALL(0x128, void, (uint32_t, uint32_t))(pin, value);
}

V5_SDK_FUNCTION uint32_t vexSystemStartupOptions(void) {
    return V5_SDK_CALL(0x12c, uint32_t, (void))();
}

/// Exits the current user program, returning to the main program screen.
V5_SDK_FUNCTION void vexSystemExitRequest(void) {
    V5_SDK_CALL(0x130, void, (void))();
}

/// Returns the time since program start with microsecond precision.
V5_SDK_FUNCTION uint64_t vexSystemHighResTimeGet(void) {
    return V5_SDK_CALL(0x134, uint64_t, (void))();
}

/// Returns the time since power on with microsecond precision.
V5_SDK_FUNCTION uint64_t vexSystemPowerupTimeGet(void) {
    return V5_SDK_CALL(0x138, uint64_t, (void))();
}

/// Returns the address in memory of a linked file to the current user program, or `0`, if no file is linked.
///
/// VEXos's internal filesystem structure allows user programs to "link" other external binary packages =>
/// similar
V5_SDK_FUNCTION uint32_t vexSystemLinkAddrGet(void) {
    return V5_SDK_CALL(0x13c, uint32_t, (void))();
}

V5_SDK_FUNCTION uint32_t vexSystemUsbStatus(void) {
    return V5_SDK_CALL(0x174, uint32_t, (void))();
}

V5_SDK_FUNCTION void vexSystemTimerStop(void) {
    V5_SDK_CALL(0x8c0, void, (void))();
}

V5_SDK_FUNCTION void vexSystemTimerClearInterrupt(void) {
    V5_SDK_CALL(0x8c4, void, (void))();
}

V5_SDK_FUNCTION int32_t vexSystemTimerReinitForRtos(uint32_t priority, void (*handler)(void *)) {
    return V5_SDK_CALL(0x8c8, int32_t, (uint32_t, void (*)(void *)))(priority, handler);
}

V5_SDK_FUNCTION void vexSystemApplicationIRQHandler(uint32_t ulICCIAR) {
    V5_SDK_CALL(0x8cc, void, (uint32_t))(ulICCIAR);
}

V5_SDK_FUNCTION int32_t vexSystemWatchdogReinitRtos(void) {
    return V5_SDK_CALL(0x8d0, int32_t, (void))();
}

V5_SDK_FUNCTION uint32_t vexSystemWatchdogGet(void) {
    return V5_SDK_CALL(0x8d4, uint32_t, (void))();
}

V5_SDK_FUNCTION void vexSystemBoot(void) {
    V5_SDK_CALL(0x910, void, (void))();
}

V5_SDK_FUNCTION void vexSystemUndefinedException(void) {
    V5_SDK_CALL(0x914, void, (void))();
}

V5_SDK_FUNCTION void vexSystemFIQInterrupt(void) {
    V5_SDK_CALL(0x918, void, (void))();
}

V5_SDK_FUNCTION void vexSystemIRQInterrupt(void) {
    V5_SDK_CALL(0x91c, void, (void))();
}

V5_SDK_FUNCTION void vexSystemSWInterrupt(void) {
    V5_SDK_CALL(0x920, void, (void))();
}

V5_SDK_FUNCTION void vexSystemDataAbortInterrupt(void) {
    V5_SDK_CALL(0x924, void, (void))();
}

V5_SDK_FUNCTION void vexSystemPrefetchAbortInterrupt(void) {
    V5_SDK_CALL(0x928, void, (void))();
}

V5_SDK_FUNCTION int32_t vex_vprintf(const char *format, va_list args) {
    return V5_SDK_CALL(0x0f0, int32_t, (const char *, va_list))(format, args);
}

V5_SDK_FUNCTION int32_t vex_vsprintf(char *out, const char *format, va_list args) {
    return V5_SDK_CALL(0x0f4, int32_t, (char *, const char *, va_list))(out, format, args);
}

V5_SDK_FUNCTION int32_t vex_vsnprintf(char *out, uint32_t max_len, const char *format, va_list args) {
    return V5_SDK_CALL(0x0f8, int32_t, (char *, uint32_t, const char *, va_list))(out, max_len, format, args);
}

V5_SDK_FUNCTION int32_t vex_printf(const char *format, ...) {
    va_list args;
    va_start(args, format);
    const int32_t result = vex_vprintf(format, args);
    va_end(args);
    return result;
}

V5_SDK_FUNCTION int32_t vex_sprintf(char *out, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const int32_t result = vex_vsprintf(out, format, args);
    va_end(args);
    return result;
}

V5_SDK_FUNCTION int32_t vex_snprintf(char *out, uint32_t max_len, const char *format, ...) {
    va_list args;
    va_start(args, format);
    const int32_t result = vex_vsnprintf(out, max_len, format, args);
    va_end(args);
    return result;
}

V5_SDK_FUNCTION uint32_t vexSystemVersion(void) {
    return *(const volatile uint32_t *)(V5_SDK_TABLE + 0x1000);
}

V5_SDK_FUNCTION uint32_t vexStdlibVersion(void) {
    return *(const volatile uint32_t *)(V5_SDK_TABLE + 0x1004);
}

/// special use only ! Talk to James.
V5_SDK_FUNCTION int32_t vexScratchMemoryPtr(void **ptr) {
    if (!ptr) {
        return 0;
    }
    const int32_t size = *(const volatile int32_t *)(V5_SDK_TABLE + 0x01c);
    *ptr = size > 0 ? *(void *const volatile *)(V5_SDK_TABLE + 0x018) : NULL;
    return size;
}

#ifdef __cplusplus
}
#endif
