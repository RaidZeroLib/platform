"""Render the C++ definitions for a target's embedded assets."""

import json
import os
import sys
from pathlib import Path


def render(owner: str, assets: list[str]) -> str:
    parts = ["#include <v5/assets.hpp>\n"]
    owner_argument = f"{json.dumps(owner)}, " if owner else ""
    paths: dict[str, str] = {}
    for index, (name, path) in enumerate(zip(assets[::2], assets[1::2], strict=True)):
        if name in paths:
            first, second = (os.path.relpath(source) for source in (paths[name], path))
            raise ValueError(f"assets {first} and {second}, both named {name}: rename one of them")
        paths[name] = path
        symbol = f"v5_asset_{index}"
        assembly = (
            f'.pushsection .rodata.{symbol}, "a"\n'
            f".balign 16\n{symbol}_start:\n"
            f".incbin {json.dumps(path, ensure_ascii=False)}\n"
            f"{symbol}_end:\n.popsection\n"
        )
        asset_name = json.dumps(name, ensure_ascii=False)
        parts.append(f'''
__asm__({json.dumps(assembly, ensure_ascii=False)});
extern const std::byte {symbol}_start[] __asm__("{symbol}_start");
extern const std::byte {symbol}_end[] __asm__("{symbol}_end");
template <> std::span<const std::byte> v5::asset<{owner_argument}{asset_name}>() {{
    return {{{symbol}_start, {symbol}_end}};
}}
''')
    return "".join(parts)


if __name__ == "__main__":
    output, owner, *assets = sys.argv[1:]
    destination = Path(output)
    try:
        content = render(owner, assets).encode()
    except ValueError as error:
        sys.exit(str(error))
    if not destination.is_file() or destination.read_bytes() != content:
        destination.write_bytes(content)
