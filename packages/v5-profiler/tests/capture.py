"""Upload one benchmark to an empty slot or replace an earlier PC probe. Requires wired USB."""

import argparse
import asyncio
import subprocess
import time
from pathlib import Path

import serial
from pixi_v5.ports import find_devices


async def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("probe", choices=["baseline", "bezier", "opt-in", "timed"])
    parser.add_argument("--slot", type=int, required=True, choices=range(1, 9))
    parser.add_argument("--repeat", type=int, default=1)
    parser.add_argument("--profile", action="store_true", help="use the opt-in build with sampling enabled")
    args = parser.parse_args()
    if args.profile and args.probe != "opt-in":
        parser.error("--profile only applies to opt-in")
    if args.repeat < 1:
        parser.error("--repeat must be positive")
    devices = find_devices()
    if len(devices) != 1 or not devices[0].user:
        parser.error("Connect one V5 Brain via USB")
    dev = devices[0]
    folder = Path("build") / args.probe
    binary = folder / ("on.bin" if args.profile else "programs/Sample.bin")
    marker = b"DONE\n"
    if args.probe == "timed":
        marker = b"V5SAMPLE" + (99999).to_bytes(4, "little")
    if args.probe == "opt-in" and not args.profile:
        marker = b"PATH "
    with serial.Serial(dev.user, 115200, timeout=0.1) as port:
        for i in range(args.repeat):
            port.reset_input_buffer()
            async with dev.connect() as c:
                if (await c.system_info()).current_program:
                    parser.error("Brain must be idle")
                slots = {s.slot: s.name for s in await c.slots()}
                if slots.get(args.slot) not in (None, "PC probe") or (i and args.slot not in slots):
                    parser.error("Select an empty slot or an existing PC probe")
                if i:
                    await c.run_program(args.slot)
            if not i:
                subprocess.run(
                    [
                        "pixi-v5",
                        "upload",
                        "--file",
                        binary,
                        "--slot",
                        str(args.slot),
                        "--mode",
                        "direct",
                        "--name",
                        "PC probe",
                        "--after",
                        "run",
                    ],
                    check=True,
                )
            try:
                data = bytearray()
                deadline = time.monotonic() + 20
                while time.monotonic() < deadline and marker not in data:
                    data.extend(port.read(4096))
                data.extend(port.read(4096))
                dest = binary.with_suffix(f".{i}.raw")
                dest.write_bytes(data)
                print(dest, len(data), "bytes")
                if marker not in data:
                    raise TimeoutError("Incomplete capture")
            finally:
                async with dev.connect() as c:
                    if (await c.system_info()).current_program == args.slot:
                        await c.stop_program()
                        await asyncio.sleep(0.55)


if __name__ == "__main__":
    asyncio.run(main())
