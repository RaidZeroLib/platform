"""Configure and build a project in its active Pixi environment."""

import argparse
from dataclasses import dataclass
import os
from pathlib import Path
import re
import subprocess

from .clangd import merge_compile_commands, read_cache


def add_definitions(parser: argparse.ArgumentParser) -> None:
    parser.add_argument("-D", dest="definitions", action="append", default=[],
                        metavar="KEY[:TYPE]=VALUE", help="set a CMake cache entry (repeatable)")


def configure_definitions(values: list[str], testing: bool) -> list[str]:
    definitions = []
    for item in values:
        key, _, value = item.partition("=")
        key = key.split(":", 1)[0]
        if key in {"CMAKE_TOOLCHAIN_FILE", "CMAKE_PREFIX_PATH", "CMAKE_GENERATOR", "V5_TOOLCHAIN"}:
            raise ValueError(f"{key} is set by v5-cmake for the selected mode and Pixi environment")
        if key == "BUILD_TESTING" and testing:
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


@dataclass(frozen=True)
class Project:
    root: Path
    build_dir: Path

    def run_tool(self, name: str, *args: str) -> None:
        subprocess.run([name, *args], cwd=self.root, env=cmake_environment(), check=True)

    def build(self, target: str | None = None) -> None:
        options = ["--target", target] if target else []
        self.run_tool("cmake", "--build", str(self.build_dir), *options)


def configure(mode: str | None, definitions: list[str], *, testing: bool = False) -> Project:
    definitions = configure_definitions(definitions, testing)
    manifest = os.environ.get("PIXI_PROJECT_MANIFEST")
    prefix_name = os.environ.get("CONDA_PREFIX")
    environment = os.environ.get("PIXI_ENVIRONMENT_NAME", "")
    if not manifest or not prefix_name or not re.fullmatch(r"[A-Za-z0-9_][A-Za-z0-9_-]*", environment):
        raise ValueError("run v5-cmake in a Pixi workspace with 'pixi run -e <environment>'")
    root = Path(manifest).resolve().parent
    prefix = Path(prefix_name).resolve()
    build = root / "build" / environment
    project = Project(root, build)

    path = prefix / "share/v5-toolchain/toolchain.cmake"
    if mode == "v5" and not path.is_file():
        raise ValueError(f"missing {path}. Install a V5 toolchain such as v5-gcc in '{environment}'.")
    toolchain = str(path) if mode != "host" and path.is_file() else ""

    options = [
        "-S", str(root), "-B", str(build), "-G", "Ninja",
        f"-DCMAKE_PREFIX_PATH={prefix}",
    ]
    cache = read_cache(build)
    if cache and cache.get("CMAKE_TOOLCHAIN_FILE", "") != toolchain:
        options.append("--fresh")
    if toolchain:
        options.extend(("--toolchain", toolchain))

    if testing:
        options.append("-DBUILD_TESTING:BOOL=ON")
    options.extend(definitions)
    project.run_tool("cmake", *options)
    merge_compile_commands(build.parent)
    return project
