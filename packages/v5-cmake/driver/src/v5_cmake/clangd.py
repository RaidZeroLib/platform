"""Merge CMake compilation databases for clangd."""

import json
import os
import shlex
import shutil
from pathlib import Path
from tempfile import NamedTemporaryFile

from .cmake import read_cache


def merge_compile_commands(build_root: Path) -> None:
    databases = []
    for database in build_root.glob("*/compile_commands.json"):
        cache = read_cache(database.parent)
        home = cache.get("CMAKE_HOME_DIRECTORY")
        if not home or Path(home) != build_root.parent:
            continue
        toolchain = cache.get("CMAKE_TOOLCHAIN_FILE")
        if toolchain and not Path(toolchain).is_file():
            continue
        try:
            entries = json.loads(database.read_text())
        except (FileNotFoundError, json.JSONDecodeError):
            # Another environment may be configuring while we read its database.
            continue
        is_v5 = toolchain is not None and Path(toolchain).parent.name == "v5-toolchain"
        databases.append((not is_v5, database.parent.name, entries))

    by_source: dict[str, dict] = {}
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

    output = NamedTemporaryFile(mode="w", encoding="utf-8", dir=build_root, delete=False)
    temporary = Path(output.name)
    try:
        with output:
            json.dump(list(by_source.values()), output, indent=2)
            output.write("\n")
        temporary.replace(build_root / "compile_commands.json")
    finally:
        temporary.unlink(missing_ok=True)
