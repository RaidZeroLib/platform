"""Merge CMake compilation databases for clangd."""

import json
import os
from pathlib import Path
import re
import shlex
import shutil
from tempfile import NamedTemporaryFile


def read_cache(build: Path) -> dict[str, str]:
    cache = build / "CMakeCache.txt"
    if not cache.is_file():
        return {}
    return dict(
        (match[1], match[2])
        for match in re.finditer(r"^([^/#\n][^:\n]*):[^=\n]*=(.*)$", cache.read_text(), re.MULTILINE)
    )


def merge_compile_commands(build_root: Path) -> None:
    databases = []
    for database in sorted(build_root.glob("*/compile_commands.json")):
        cache = read_cache(database.parent)
        if cache.get("CMAKE_HOME_DIRECTORY") != str(build_root.parent):
            continue
        toolchain = cache.get("CMAKE_TOOLCHAIN_FILE")
        if toolchain and not Path(toolchain).is_file():
            continue
        try:
            entries = json.loads(database.read_text())
        except (FileNotFoundError, json.JSONDecodeError):
            # Another environment may be configuring while we read its database.
            continue
        databases.append((not bool(toolchain), database.parent.name, entries))

    by_source = {}
    for _, _, entries in sorted(databases):
        for entry in sorted(entries, key=lambda value: json.dumps(value, sort_keys=True)):
            directory = Path(entry["directory"])
            source = (directory / entry["file"]).resolve()
            arguments = entry.get("arguments")
            if arguments is None:
                arguments = shlex.split(entry["command"], posix=os.name != "nt")
            if not arguments or not source.is_file() or not directory.is_dir():
                continue
            compiler = arguments[0].strip('"')
            compiler_path = directory / compiler
            if not compiler_path.is_file() and not shutil.which(compiler):
                continue
            by_source.setdefault(os.path.normcase(str(source)), entry)

    with NamedTemporaryFile(mode="w", encoding="utf-8", dir=build_root, delete=False) as output:
        temporary = Path(output.name)
        try:
            json.dump(list(by_source.values()), output, indent=2)
            output.write("\n")
            output.close()
            temporary.replace(build_root / "compile_commands.json")
        finally:
            temporary.unlink(missing_ok=True)
