"""Install source libraries without compiling the author's project."""

import argparse
import os
from pathlib import Path
from tempfile import TemporaryDirectory

from . import cmake


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("install", help="install source libraries from the current directory")
    parser.add_argument("names", metavar="name", nargs="+", help="library components to install")
    parser.add_argument("--prefix", type=Path, help="installation directory (default: $PREFIX)")
    cmake.add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    destination = args.prefix or os.environ.get("PREFIX")
    if not destination:
        raise ValueError("install requires --prefix or the PREFIX environment variable")
    prefix = Path(destination).resolve()

    with TemporaryDirectory(prefix="v5-install-") as build:
        project = cmake.Build(Path.cwd(), Path(build))
        project.configure(args.definitions)
        for name in args.names:
            project.run_tool("cmake", "--install", build, "--prefix", prefix.as_posix(), "--component", name)

            # CMake succeeds for unknown components, and a previous install may still be on disk.
            config = prefix / "share" / "cmake" / name / f"{name}Config.cmake"
            manifest = project.build_dir / f"install_manifest_{name}.txt"
            if not manifest.is_file() or config not in map(Path, manifest.read_text(encoding="utf-8").splitlines()):
                raise ValueError(f"component {name!r} did not install {config}")
    return 0
