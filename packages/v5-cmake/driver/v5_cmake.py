"""Configure and build a CMake project in its active Pixi environment."""

import argparse
import json
import os
from pathlib import Path
import re
import shlex
import shutil
import subprocess
import sys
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


def run(args: argparse.Namespace) -> None:
    manifest = os.environ.get("PIXI_PROJECT_MANIFEST")
    prefix_name = os.environ.get("CONDA_PREFIX")
    environment = os.environ.get("PIXI_ENVIRONMENT_NAME", "")
    if not manifest or not prefix_name or not re.fullmatch(r"[A-Za-z0-9_][A-Za-z0-9_-]*", environment):
        raise ValueError("run v5-cmake in a Pixi workspace with 'pixi run -e <environment>'")
    root = Path(manifest).resolve().parent
    prefix = Path(prefix_name).resolve()
    build = root / "build" / environment
    mode = args.mode if args.command == "configure" else ("host" if args.command == "test" else "v5")

    toolchain = ""
    if mode == "v5":
        path = prefix / "share/v5-toolchain/toolchain.cmake"
        if not path.is_file():
            raise ValueError(f"missing {path}. Install a V5 toolchain such as v5-gcc in '{environment}'.")
        toolchain = str(path)

    def tool(name: str) -> str:
        executable = shutil.which(name, path=os.pathsep.join((str(prefix / "bin"), str(prefix / "Library/bin"), str(prefix))))
        if not executable:
            raise ValueError(f"could not find {name} in the active Pixi prefix {prefix}")
        return executable

    cmake = tool("cmake")
    configure = [
        cmake, "-S", str(root), "-B", str(build), "-G", "Ninja",
        f"-DCMAKE_PREFIX_PATH={prefix}", f"-DCMAKE_MAKE_PROGRAM={tool('ninja')}",
        f"-DV5_TEST={'ON' if args.command == 'test' or mode == 'host' else 'OFF'}",
    ]
    cache = read_cache(build)
    if cache and cache.get("CMAKE_TOOLCHAIN_FILE", "") != toolchain:
        configure.append("--fresh")
    if toolchain:
        configure.extend(("--toolchain", toolchain))

    subprocess.run(configure, cwd=root, check=True)
    merge_compile_commands(build.parent)

    if args.command == "configure":
        return
    build_command = [cmake, "--build", str(build)]
    if args.command == "build" and args.target:
        build_command.extend(("--target", args.target))
    subprocess.run(build_command, cwd=root, check=True)
    if args.command == "test":
        command = [tool("ctest"), "--test-dir", str(build), "--output-on-failure"]
        for flag, value in (("-R", args.tests_regex), ("-L", args.label_regex)):
            if value is not None:
                command.extend((flag, value))
        subprocess.run(command, cwd=root, check=True)


def main() -> int:
    parser = argparse.ArgumentParser(prog="v5-cmake")
    commands = parser.add_subparsers(dest="command", required=True)
    commands.add_parser("configure").add_argument("--mode", required=True, choices=("v5", "host", "package"))
    commands.add_parser("build").add_argument("--target")
    tests = commands.add_parser("test")
    tests.add_argument("-R", dest="tests_regex")
    tests.add_argument("-L", dest="label_regex")
    try:
        run(parser.parse_args())
    except subprocess.CalledProcessError as error:
        return error.returncode if error.returncode > 0 else 128 - error.returncode
    except (OSError, ValueError) as error:
        print(f"v5-cmake: {error}", file=sys.stderr)
        return 1
    return 0
