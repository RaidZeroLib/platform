"""Build installed libraries in independent CMake consumers."""

import argparse
import subprocess
import sys
from pathlib import Path
from tempfile import TemporaryDirectory

from .cmake import Build


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("check-library", help="build an installed source library in a fresh consumer")
    parser.add_argument("names", metavar="name", nargs="+", help="installed source libraries to check")
    parser.add_argument(
        "--prefix", type=Path, help="prefix containing the libraries (default: the driver's Python prefix)"
    )
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    consumer = Path(__file__).parent / "resources" / "check-library"
    prefix = (args.prefix or Path(sys.prefix)).resolve()
    for name in args.names:
        print(f"Checking {name}", flush=True)
        with TemporaryDirectory(prefix="v5-check-") as build:
            project = Build(consumer, Path(build))
            try:
                project.configure([f"V5_CHECK_PREFIX={prefix}", f"LIBRARY={name}"], prefix=prefix)
                project.build()
            except subprocess.CalledProcessError:
                print(f"{name} failed to build in an independent project.", file=sys.stderr)
                raise
        print(f"Checked {name}", flush=True)
    return 0
