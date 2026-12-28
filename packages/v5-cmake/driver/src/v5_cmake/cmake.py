"""CMake invocation shared by workspace and packaging commands."""

import argparse
import os
import re
import subprocess
import sys
from dataclasses import dataclass
from pathlib import Path


def read_cache(build: Path) -> dict[str, str]:
    cache = build / "CMakeCache.txt"
    if not cache.is_file():
        return {}
    return dict(
        (match[1], match[2])
        for match in re.finditer(r"^([^/#\n][^:\n]*):[^=\n]*=(.*)$", cache.read_text(), re.MULTILINE)
    )


def add_definitions(parser: argparse.ArgumentParser) -> None:
    parser.add_argument(
        "-D",
        dest="definitions",
        action="append",
        default=[],
        metavar="KEY[:TYPE]=VALUE",
        help="set a CMake cache entry (repeatable)",
    )


def configure_definitions(values: list[str], testing: bool) -> list[str]:
    definitions = []
    for item in values:
        key, _, value = item.partition("=")
        key = key.split(":", 1)[0]
        if key in {"CMAKE_TOOLCHAIN_FILE", "CMAKE_PREFIX_PATH", "CMAKE_GENERATOR", "V5_TOOLCHAIN", "V5_HOST_TOOLCHAIN"}:
            raise ValueError(f"{key} is set by v5-cmake for the current environment")
        if key == "BUILD_TESTING" and testing:
            if value.upper() not in {"1", "ON", "YES", "TRUE", "Y"}:
                raise ValueError("v5-cmake test requires BUILD_TESTING=ON")
        definitions.append(f"-D{item}")
    return definitions


def find_toolchain(directory: Path) -> Path | None:
    files = list(directory.glob("*.cmake"))
    if len(files) > 1:
        raise ValueError(f"multiple toolchains installed in {directory}")
    return files[0] if files else None


def cmake_environment() -> dict[str, str]:
    # The driver selects the toolchain explicitly. CMake also reads this environment
    # variable in nested compiler probes, even when the outer cache specifies a toolchain.
    environment = os.environ.copy()
    environment.pop("CMAKE_TOOLCHAIN_FILE", None)
    return environment


@dataclass(frozen=True)
class Build:
    root: Path
    build_dir: Path

    def run_tool(self, name: str, *args: str) -> None:
        subprocess.run([name, *args], cwd=self.root, env=cmake_environment(), check=True)

    def build(self, target: str | None = None) -> None:
        options = ["--target", target] if target else []
        self.run_tool("cmake", "--build", str(self.build_dir), *options)

    def configure(
        self, definitions: list[str], *, prefix: Path | None = None, testing: bool = False, require_v5: bool = False
    ) -> None:
        flags = configure_definitions(definitions, testing)
        tools = Path(sys.prefix).resolve()
        v5 = find_toolchain(tools / "share/v5-toolchain")
        if require_v5 and not v5:
            raise ValueError("build requires a V5 toolchain such as v5-gcc in this environment")
        if testing and v5:
            raise ValueError("test requires a host environment without a V5 toolchain")

        toolchain = v5 or find_toolchain(tools / "share/v5-host-toolchain")

        search = f"{prefix};{tools}" if prefix and prefix != tools else str(tools)
        options = ["-S", str(self.root), "-B", str(self.build_dir), "-G", "Ninja", f"-DCMAKE_PREFIX_PATH={search}"]
        cache = read_cache(self.build_dir)
        cached = cache.get("CMAKE_TOOLCHAIN_FILE")
        previous = Path(cached) if cached else None
        if cache and previous != toolchain:
            options.append("--fresh")
        if toolchain:
            options.extend(("--toolchain", str(toolchain)))
        if testing:
            options.append("-DBUILD_TESTING:BOOL=ON")
        self.run_tool("cmake", *options, *flags)
