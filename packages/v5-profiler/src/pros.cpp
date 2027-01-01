#include <unistd.h>

#include <cstdint>
#include <cstring>

#include "main.h"
extern "C" {
volatile uint32_t v5_profile_count, v5_profile_limit;
struct Record {
    uint32_t pc, task;
};
Record v5_profile_samples[10000];
char v5_profile_names[64][32];
}
// PROS 4.2.3 saves the interrupted PC at IRQ SP + 4. The task control block
// stores pcTaskName at 52 and uxTCBNumber at 84. Check these on kernel updates.
// Copy names while the task exists because competition tasks reuse storage.
asm(R"(
.pushsection .text.sampler,"ax",%progbits
.arm
.align 2
.global __wrap_FreeRTOS_Tick_Handler
.type __wrap_FreeRTOS_Tick_Handler,%function
__wrap_FreeRTOS_Tick_Handler:
  push {r0-r3,r12,lr}
  ldr r0,=v5_profile_count
  ldr r1,[r0]
  ldr r2,=v5_profile_limit
  ldr r2,[r2]
  cmp r1,r2
  bhs 2f
  mrs r2,cpsr
  cpsid i,#18
  ldr r3,[sp,#4]
  msr cpsr_c,r2
  ldr r2,=v5_profile_samples
  add r2,r2,r1,lsl #3
  str r3,[r2]
  ldr r12,=pxCurrentTCB
  ldr r12,[r12]
  ldr r3,[r12,#84]
  str r3,[r2,#4]
  cmp r3,#64
  bhs 1f
  ldr r2,=v5_profile_names
  add r2,r2,r3,lsl #5
  ldrb r3,[r2]
  cmp r3,#0
  bne 1f
  add r12,r12,#52
  mov lr,#8
0:
  ldr r3,[r12],#4
  str r3,[r2],#4
  subs lr,lr,#1
  bne 0b
1:
  add r1,r1,#1
  str r1,[r0]
2:
  pop {r0-r3,r12,lr}
  b __real_FreeRTOS_Tick_Handler
.size __wrap_FreeRTOS_Tick_Handler, .-__wrap_FreeRTOS_Tick_Handler
.ltorg
.thumb
.popsection
)");
static void send(unsigned index, const void* data, unsigned len) {
    struct {
        char magic[8];
        unsigned index, len, crc;
        char payload[256];
    } frame{{'V', '5', 'S', 'A', 'M', 'P', 'L', 'E'}, index, len, 0, {}};
    memcpy(frame.payload, data, len);
    unsigned crc = ~0u;
    for (unsigned j = 0; j < len; j++) {
        crc ^= (unsigned char)frame.payload[j];
        for (int k = 0; k < 8; k++) crc = (crc >> 1) ^ ((crc & 1) ? 0xedb88320 : 0);
    }
    frame.crc = ~crc;
    write(1, &frame, 20 + len);
    pros::delay(6);
}
static void report(void*) {
    while (v5_profile_count < 10000) pros::delay(25);
    for (unsigned i = 0; i < 64; i++)
        if (v5_profile_names[i][0]) send(10000 + i, v5_profile_names[i], strnlen(v5_profile_names[i], 32));
    for (unsigned i = 0; i < 10000; i += 32) send(i, &v5_profile_samples[i], i + 32 > 10000 ? 128 : 256);
    send(99999, "END", 3);
}
extern "C" void __real_user_initialize();
extern "C" void __wrap_user_initialize() {
    v5_profile_limit = 10000;
    pros::c::task_create(report, nullptr, 7, TASK_STACK_DEPTH_DEFAULT, "Profiler");
    __real_user_initialize();
}
