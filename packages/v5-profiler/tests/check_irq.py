import struct
import subprocess
from collections import Counter
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_CPSR,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
    UC_ARM_REG_SPSR,
    UC_CPU_ARM_CORTEX_A9,
)

elf = Path("build/baseline/programs/Sample.elf")
s = {
    p[2]: int(p[0], 16)
    for line in subprocess.check_output(["arm-none-eabi-nm", str(elf)], text=True).splitlines()
    if len(p := line.split()) == 3
}
u = Uc(UC_ARCH_ARM, UC_MODE_ARM)
u.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_A9)
u.mem_map(0x3800000, 0x1000000)
u.mem_write(0x3800000, elf.with_suffix(".bin").read_bytes())


def put(addr, val):
    u.mem_write(addr, struct.pack("<I", val))


def get(addr):
    return struct.unpack("<I", u.mem_read(addr, 4))[0]


assert get(s["rtos_tick_interrupt_config"] + 8) == s["__wrap_FreeRTOS_Tick_Handler"]


def check(pc, wanted, actual, n, mask):
    put(s["watched"], wanted)
    put(s["pxCurrentTCB"], actual)
    put(s["count"], n)
    u.reg_write(UC_ARM_REG_CPSR, 0x13 | mask)
    u.reg_write(UC_ARM_REG_SP, 0x4610000)
    u.reg_write(UC_ARM_REG_CPSR, 0x92)
    u.reg_write(UC_ARM_REG_SP, 0x4600000)
    u.reg_write(UC_ARM_REG_SPSR, 0x3F)
    u.reg_write(UC_ARM_REG_LR, pc + 4)
    irq = s["FreeRTOS_IRQ_Handler"]
    u.emu_start(irq, irq + 20, count=5)
    assert u.reg_read(UC_ARM_REG_SP) == 0x4610000
    u.reg_write(UC_ARM_REG_CPSR, 0x13 | mask)
    regs = [UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_R2, UC_ARM_REG_R3, UC_ARM_REG_LR]
    for i, r in enumerate(regs):
        u.reg_write(r, 0xCAFE + i)
    u.emu_start(s["__wrap_FreeRTOS_Tick_Handler"], s["FreeRTOS_Tick_Handler"], count=40)
    assert u.reg_read(UC_ARM_REG_PC) == s["FreeRTOS_Tick_Handler"]
    assert u.reg_read(UC_ARM_REG_CPSR) & 255 == 0x33 | mask
    assert u.reg_read(UC_ARM_REG_SP) == 0x4610000
    for i, r in enumerate(regs):
        assert u.reg_read(r) == 0xCAFE + i
    capture = wanted != 0 and actual == wanted and n < 2048
    assert get(s["count"]) == n + capture
    if capture:
        assert get(s["samples"] + 4 * n) == pc
    u.reg_write(UC_ARM_REG_CPSR, 0x92)
    assert u.reg_read(UC_ARM_REG_SP) == 0x4600000 - 8 and get(0x4600000 - 4) == pc


for mask in [0, 128]:
    for wanted, actual, n in [(1, 1, 0), (1, 1, 2047), (1, 1, 2048), (0, 1, 4), (1, 2, 4)]:
        for pc in [s["phaseA"] + 6, s["phaseB"] + 8]:
            check(pc, wanted, actual, n, mask)
print("20 emulated checks passed.")
# Execute each compiled workload in a second ARM instance. Inject its PC into
# the actual handler prologue and test tick wrapper at instruction intervals.

cpu = Uc(UC_ARCH_ARM, UC_MODE_ARM)
cpu.ctl_set_cpu_model(UC_CPU_ARM_CORTEX_A9)
cpu.mem_map(0x3800000, 0x1000000)
cpu.mem_write(0x3800000, elf.with_suffix(".bin").read_bytes())
cpu.reg_write(UC_ARM_REG_SP, 0x4500000)
n = 0
for phase in ("phaseA", "phaseB"):
    pc = s[phase]
    end = 0x04400000
    cpu.reg_write(UC_ARM_REG_LR, end | 1)
    while pc != end:
        cpu.emu_start(pc | 1, end, count=997)
        pc = cpu.reg_read(UC_ARM_REG_PC)
        if pc == end:
            break
        check(pc, 1, 1, n, 128)
        n += 1
        assert n < 2048
pcs = [get(s["samples"] + 4 * i) for i in range(n)]
names = subprocess.check_output(
    ["arm-none-eabi-addr2line", "-e", str(elf), "-fC", *map(hex, pcs)], text=True
).splitlines()
print(Counter(names[::2]), Counter(names[1::2]))
assert Counter(names[::2]) == {"phaseA": 60, "phaseB": 120}
with open("build/baseline/simulated.txt", "w") as f:
    print("SAMPLE", n, len(set(pcs)), file=f)
    for pc, hits in Counter(pcs).items():
        print(f"PC {pc:08x} {hits}", file=f)
    print("DONE", file=f)
