"""Build installed libraries in independent CMake consumers."""

from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from .build import cmake_environment, find_tool


def check_library(
    names: list[str],
    *,
    prefix: Path | None = None,
    host: bool = False,
) -> None:
    tools = Path(sys.prefix).resolve()
    share = tools / "share/v5-cmake"
    prefix = (prefix or tools).resolve()
    libraries = {
        config.parent.name
        for config in prefix.glob("share/cmake/*/*Config.cmake")
        if config.name == f"{config.parent.name}Config.cmake"
        and (prefix / "share" / config.parent.name / "CMakeLists.txt").is_file()
    }
    selected = names or sorted(libraries)
    for name in selected:
        if name not in libraries:
            raise ValueError(f"found no library {name} from v5_library in {prefix}")
    if not selected:
        raise ValueError(f"found no libraries from v5_library in {prefix}")

    toolchain = share.parent / "v5-toolchain/toolchain.cmake"
    if not toolchain.is_file():
        raise ValueError(f"missing {toolchain}. Install a V5 toolchain such as v5-gcc.")
    cmake = find_tool(tools, "cmake")
    ninja = find_tool(tools, "ninja")
    search_path = str(prefix) if prefix == tools else f"{prefix};{tools}"
    modes = [("V5", ["--toolchain", str(toolchain)])]
    if host:
        modes.append(("host", []))
    environment = cmake_environment()
    for name in selected:
        for mode, options in modes:
            print(f"Checking {name} on {mode}", flush=True)
            with TemporaryDirectory(prefix="v5-check-") as build:
                try:
                    subprocess.run([
                        cmake, "-S", str(share / "check-library"), "-B", build, "-G", "Ninja",
                        f"-DCMAKE_MAKE_PROGRAM={ninja}", f"-DCMAKE_PREFIX_PATH={search_path}",
                        f"-DV5_CHECK_PREFIX={prefix}", f"-DLIBRARY={name}",
                        *options,
                    ], env=environment, check=True)
                    subprocess.run([cmake, "--build", build], env=environment, check=True)
                except subprocess.CalledProcessError:
                    print(f"{name} doesn't build on {mode} in a project of its own: see above.", file=sys.stderr)
                    raise
        print(f"Checked {name}", flush=True)
