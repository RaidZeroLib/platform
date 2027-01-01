"""Check the mixed binary and log capture from the timed probe."""

import argparse
import re
import struct
import subprocess
import zlib
from collections import Counter
from pathlib import Path

MAGIC = b"V5SAMPLE"


def decode(data: bytes):
    names = {}
    samples = {}
    logs = bytearray()
    start = 0
    while (i := data.find(MAGIC, start)) != -1:
        logs.extend(data[start:i])
        index, size, crc = struct.unpack_from("<III", data, i + len(MAGIC))
        start = i + 20 + size
        payload = data[i + 20 : start]
        if len(payload) != size or zlib.crc32(payload) != crc:
            raise ValueError(f"Corrupt packet at {index}")
        if index == 99999 and payload == b"END":
            logs.extend(data[start:])
            break
        if 10000 <= index < 10064:
            names[index - 10000] = payload.decode(errors="replace")
        elif index < 10000:
            for offset, sample in enumerate(struct.iter_unpack("<II", payload)):
                samples[index + offset] = sample
        else:
            raise ValueError(f"Invalid index {index}")
    else:
        raise ValueError("Missing end packet")
    if sorted(samples) != list(range(10000)):
        raise ValueError(f"Expected 10000 samples, received {len(samples)}")
    return names, [samples[i] for i in range(10000)], logs


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("capture", type=Path)
    parser.add_argument("--elf", type=Path)
    parser.add_argument("--task", type=int)
    args = parser.parse_args()
    names, samples, logs = decode(args.capture.read_bytes())
    lines = list(map(int, re.findall(rb"LOG (\d+)\n", logs)))
    print(f"Log lines: {len(lines)}, contiguous from zero: {lines == list(range(len(lines)))}")
    for task, count in Counter(t for pc, t in samples).most_common():
        print(task, names.get(task, "unknown"), count)
    if args.elf:
        pcs = Counter(pc for pc, t in samples if args.task in (None, t))
        if not pcs:
            parser.error("No samples for this task")
        frames = subprocess.check_output(["arm-none-eabi-addr2line", "-fC", "-e", args.elf, *map(hex, pcs)], text=True)
        hits: Counter[str] = Counter()
        for name, weight in zip(frames.splitlines()[::2], pcs.values(), strict=True):
            hits[name] += weight
        for name, count in hits.most_common(10):
            print(count, name)


if __name__ == "__main__":
    main()
