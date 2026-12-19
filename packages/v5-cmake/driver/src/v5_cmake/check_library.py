"""Build installed libraries in independent CMake consumers."""

import argparse
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from .project import cmake_environment


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("check-library", help="build an installed source library in a fresh consumer")
    parser.add_argument("names", metavar="name", nargs="+", help="installed source libraries to check")
    parser.add_argument("--prefix", type=Path, help="prefix containing the libraries (default: the driver's Python prefix)")
    parser.add_argument("--toolchain", type=Path, metavar="FILE",
                       help="CMake toolchain file (default: use the native compiler)")
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    check_library(args.names, prefix=args.prefix, toolchain=args.toolchain)
    return 0


def check_library(
    names: list[str],
    *,
    prefix: Path | None = None,
    toolchain: Path | None = None,
) -> None:
    tools = Path(sys.prefix).resolve()
    consumer = Path(__file__).parent / "resources" / "check-library"
    prefix = (prefix or tools).resolve()
    options = []
    if toolchain is not None:
        toolchain = toolchain.resolve()
        if not toolchain.is_file():
            raise ValueError(f"missing toolchain file: {toolchain}")
        options = ["--toolchain", str(toolchain)]
    search_path = str(prefix) if prefix == tools else f"{prefix};{tools}"
    environment = cmake_environment()
    for name in names:
        print(f"Checking {name} with {toolchain or 'the native compiler'}", flush=True)
        with TemporaryDirectory(prefix="v5-check-") as build:
            try:
                subprocess.run([
                    "cmake", "-S", str(consumer), "-B", build, "-G", "Ninja",
                    f"-DCMAKE_PREFIX_PATH={search_path}",
                    f"-DV5_CHECK_PREFIX={prefix}", f"-DLIBRARY={name}",
                    *options,
                ], env=environment, check=True)
                subprocess.run(["cmake", "--build", build], env=environment, check=True)
            except subprocess.CalledProcessError:
                print(f"{name} failed to build in an independent project.", file=sys.stderr)
                raise
        print(f"Checked {name}", flush=True)
