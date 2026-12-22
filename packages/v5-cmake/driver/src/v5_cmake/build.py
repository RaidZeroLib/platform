import argparse
import re

from . import cmake
from .configure import configure


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("build", help="configure and build for V5")
    parser.add_argument("program", nargs="?", help="V5 program to build and verify (default: build all)")
    cmake.add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    program = args.program
    if program is not None and (not re.fullmatch(r"[A-Za-z0-9_][A-Za-z0-9_.+-]*", program)
                                or program.startswith("v5-bin-")):
        raise ValueError(f"invalid V5 program target {program!r}")

    configured = configure(args.definitions, require_v5=True)
    if program is None:
        configured.build()
        return 0

    # A library with the same name must never authorize stale program artifacts.
    configured.build(f"v5-bin-{program}")
    for suffix in (".elf", ".bin"):
        artifact = configured.build_dir / "programs" / f"{program}{suffix}"
        if not artifact.is_file() or artifact.stat().st_size == 0:
            raise ValueError(f"expected artifact is missing or empty: {artifact}")
    return 0
