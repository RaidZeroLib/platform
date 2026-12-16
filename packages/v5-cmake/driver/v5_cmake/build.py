"""Configure and build a project in its active Pixi environment."""

import os
from pathlib import Path
import re
import shutil
import subprocess

from .clangd import merge_compile_commands, read_cache


def configure_definitions(command: str, values: list[str]) -> list[str]:
    definitions = []
    for item in values:
        key, value = item.split("=", 1)
        key = key.split(":", 1)[0]
        if key in {"CMAKE_TOOLCHAIN_FILE", "CMAKE_PREFIX_PATH", "CMAKE_MAKE_PROGRAM", "CMAKE_GENERATOR", "V5_TOOLCHAIN"}:
            raise ValueError(f"{key} is set by v5-cmake for the selected mode and Pixi environment")
        if key == "BUILD_TESTING" and command == "test":
            if value.upper() not in {"1", "ON", "YES", "TRUE", "Y"}:
                raise ValueError("v5-cmake test requires BUILD_TESTING=ON")
        definitions.append(f"-D{item}")
    return definitions


def cmake_environment() -> dict[str, str]:
    # The driver selects the toolchain explicitly. CMake also reads this environment
    # variable in nested compiler probes, even when the outer cache specifies a toolchain.
    environment = os.environ.copy()
    environment.pop("CMAKE_TOOLCHAIN_FILE", None)
    return environment


def find_tool(prefix: Path, name: str) -> str:
    directories = (prefix / "bin", prefix / "Library/bin", prefix)
    executable = shutil.which(name, path=os.pathsep.join(map(str, directories)))
    if not executable:
        raise ValueError(f"could not find {name} in the tools prefix {prefix}")
    return executable


def run(
    command: str,
    *,
    definitions: list[str],
    mode: str | None = None,
    target: str | None = None,
    tests_regex: str | None = None,
    label_regex: str | None = None,
) -> None:
    definitions = configure_definitions(command, definitions)
    manifest = os.environ.get("PIXI_PROJECT_MANIFEST")
    prefix_name = os.environ.get("CONDA_PREFIX")
    environment = os.environ.get("PIXI_ENVIRONMENT_NAME", "")
    if not manifest or not prefix_name or not re.fullmatch(r"[A-Za-z0-9_][A-Za-z0-9_-]*", environment):
        raise ValueError("run v5-cmake in a Pixi workspace with 'pixi run -e <environment>'")
    root = Path(manifest).resolve().parent
    prefix = Path(prefix_name).resolve()
    build = root / "build" / environment
    cross_build = mode == "v5" or command == "build"
    environment_variables = cmake_environment()

    toolchain = ""
    if cross_build:
        path = prefix / "share/v5-toolchain/toolchain.cmake"
        if not path.is_file():
            raise ValueError(f"missing {path}. Install a V5 toolchain such as v5-gcc in '{environment}'.")
        toolchain = str(path)

    cmake = find_tool(prefix, "cmake")
    configure = [
        cmake, "-S", str(root), "-B", str(build), "-G", "Ninja",
        f"-DCMAKE_PREFIX_PATH={prefix}", f"-DCMAKE_MAKE_PROGRAM={find_tool(prefix, 'ninja')}",
    ]
    cache = read_cache(build)
    fresh = bool(cache) and cache.get("CMAKE_TOOLCHAIN_FILE", "") != toolchain
    if fresh:
        configure.append("--fresh")
    if toolchain:
        configure.extend(("--toolchain", toolchain))

    if command == "test":
        configure.append("-DBUILD_TESTING:BOOL=ON")
    elif not cache or fresh:
        configure.append("-DBUILD_TESTING:BOOL=OFF")
    configure.extend(definitions)
    subprocess.run(configure, cwd=root, env=environment_variables, check=True)
    merge_compile_commands(build.parent)

    if command == "configure":
        return
    build_command = [cmake, "--build", str(build)]
    if target:
        build_command.extend(("--target", target))
    subprocess.run(build_command, cwd=root, env=environment_variables, check=True)
    if command == "test":
        test_command = [find_tool(prefix, "ctest"), "--test-dir", str(build), "--output-on-failure", "--no-tests=error"]
        for flag, value in (("-R", tests_regex), ("-L", label_regex)):
            if value is not None:
                test_command.extend((flag, value))
        subprocess.run(test_command, cwd=root, env=environment_variables, check=True)
