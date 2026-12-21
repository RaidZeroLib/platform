.syntax unified
.arm
.section .text.boot,"ax"
.global boot,saved_word,saved_size,failed

boot:
    str sp, saved_sp
    ldr sp, =0x07bf0000
    push {r0-r12,lr}
    mrs r4, cpsr
    cpsid i

    ldr r0, =0x03800000
    ldr r1, saved_size
    ldr r2, saved_word
    str r2, [r0,#32]
    bl bootstrap
    cmp r0,#0
    beq failed

    ldr r1, =0x03800000
    add r0,r1,r0
1:
    mcr p15,0,r1,c7,c11,1
    add r1,r1,#32
    cmp r1,r0
    blo 1b
    dsb

    mov r1,#0
    mcr p15,0,r1,c7,c5,0
    mcr p15,0,r1,c7,c5,6
    dsb
    isb

    msr cpsr_f,r4
    msr cpsr_c,r4
    pop {r0-r12,lr}
    ldr sp,saved_sp
    ldr pc,=0x03800020

failed:
    msr cpsr_c,r4
2:  wfi
    b 2b

saved_sp: .word 0
saved_size: .word 0
saved_word: .word 0
