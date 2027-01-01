#pragma once
#include <cstdint>
#include <cstdio>

#include "main.h"
extern "C" {
void* volatile watched;
volatile uint32_t count;
volatile uint32_t samples[2048];
}
// Only use the PROS 4.2.3 Cortex-A9 IRQ stack layout, after LR correction.
// Do not touch the FPU or call out. Preserve the original arguments and return.
asm(R"(
.pushsection .text.sampler,"ax",%progbits
.arm
.align 2
.global __wrap_FreeRTOS_Tick_Handler
.type __wrap_FreeRTOS_Tick_Handler,%function
__wrap_FreeRTOS_Tick_Handler:
  push {r0-r3}
  ldr r0, =watched
  ldr r0, [r0]
  cmp r0, #0
  beq 1f
  ldr r1, =pxCurrentTCB
  ldr r1, [r1]
  cmp r1, r0
  bne 1f
  ldr r0, =count
  ldr r1, [r0]
  cmp r1, #2048
  bhs 1f
  mrs r2, cpsr
  cpsid i, #18
  ldr r3, [sp, #4]
  msr cpsr_c, r2
  ldr r2, =samples
  str r3, [r2,r1,lsl #2]
  add r1, r1, #1
  str r1, [r0]
1:
  pop {r0-r3}
  b __real_FreeRTOS_Tick_Handler
.size __wrap_FreeRTOS_Tick_Handler, .-__wrap_FreeRTOS_Tick_Handler
.ltorg
.thumb
.popsection
)");
