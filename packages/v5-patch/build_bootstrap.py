"""Build the ARM bootstrap and export its symbol addresses for the host encoder."""

import subprocess
from pathlib import Path

package = Path("src/v5_patch")
elf = Path("boot.elf").resolve()

# Keep fixed-size memcpy calls inline without linking the ARM C library.
subprocess.run(
    [
        "arm-none-eabi-gcc",
        "-I../shared",
        "-mcpu=cortex-a9",
        "-marm",
        "-Os",
        "-ffreestanding",
        "-fbuiltin",
        "-nostdlib",
        "-Wl,-T,boot.ld",
        "boot.S",
        "bootstrap.c",
        "patch.c",
        "-o",
        elf,
    ],
    cwd="bootstrap",
    check=True,
)
subprocess.run(["arm-none-eabi-objcopy", "-O", "binary", elf, package / "boot.bin"], check=True)

symbols = {}
for line in subprocess.check_output(["arm-none-eabi-nm", "--defined-only", elf], text=True).splitlines():
    address, _, name = line.split(maxsplit=2)
    symbols[name] = int(address, 16)

with (package / "_symbols.py").open("w", encoding="ascii") as output:
    for name in ("boot", "saved_size", "saved_word", "failed"):
        print(f"{name} = {symbols[name]:#x}", file=output)
