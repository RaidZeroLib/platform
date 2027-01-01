"""Resolve one profile to JSON against the exact ELF that produced it."""

import hashlib
import json
import subprocess
import sys
from collections import Counter
from pathlib import Path


def report(elf, lines):
    data: Counter[int] = Counter()
    header = None
    for raw in lines:
        line = raw.strip().split()
        if line[:1] == ["SAMPLE"]:
            header = tuple(map(int, line[1:]))
            data.clear()
        elif header and line[:1] == ["PC"]:
            data[int(line[1], 16)] += int(line[2])
        elif header and line == ["DONE"]:
            if not data or header != (sum(data.values()), len(data)):
                raise ValueError("Empty or incomplete profile")
            frames = subprocess.check_output(
                ["arm-none-eabi-addr2line", "-fC", "-e", elf, *map(hex, data)], text=True
            ).splitlines()
            counts: Counter[str] = Counter()
            for fn, weight in zip(frames[::2], data.values(), strict=True):
                counts[fn] += weight
            return dict(
                elf_sha256=hashlib.sha256(Path(elf).read_bytes()).hexdigest(),
                samples=header[0],
                functions=[
                    dict(name=k, hits=v, percent=round(100 * v / header[0], 2)) for k, v in counts.most_common()
                ],
            )
    raise ValueError("Missing profile")


if __name__ == "__main__":
    print(json.dumps(report(sys.argv[1], sys.stdin), indent=2))
