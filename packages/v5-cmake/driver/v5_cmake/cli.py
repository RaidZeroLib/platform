"""Parse and dispatch v5-cmake commands."""

import argparse
from pathlib import Path
import re
import subprocess
import sys

from .build import run
from .check_library import check_library


def definition(value: str) -> str:
    if not re.fullmatch(r"[^:=\s]+(?::[^:=\s]+)?=.*", value, re.DOTALL):
        raise argparse.ArgumentTypeError("expected KEY[:TYPE]=VALUE")
    return value


def main() -> int:
    parser = argparse.ArgumentParser(prog="v5-cmake")
    commands = parser.add_subparsers(dest="command", required=True)
    configure = commands.add_parser("configure")
    configure.add_argument("--mode", required=True, choices=("v5", "host"))
    build = commands.add_parser("build")
    build.add_argument("--target")
    tests = commands.add_parser("test")
    tests.add_argument("-R", dest="tests_regex")
    tests.add_argument("-L", dest="label_regex")
    for command in (configure, build, tests):
        command.add_argument("-D", dest="definitions", action="append", type=definition, default=[],
                             metavar="KEY[:TYPE]=VALUE")
    check = commands.add_parser("check-library", help="build an installed source library in a fresh consumer")
    check.add_argument("names", metavar="name", nargs="*", help="libraries to check (default: all installed source libraries)")
    check.add_argument("--prefix", type=Path, help="prefix containing the libraries (default: the driver's Python prefix)")
    check.add_argument("--host", action="store_true", help="also check with the host compiler")

    arguments = vars(parser.parse_args())
    command = arguments.pop("command")
    try:
        if command == "check-library":
            check_library(**arguments)
        else:
            run(command, **arguments)
    except subprocess.CalledProcessError as error:
        return error.returncode if error.returncode > 0 else 128 - error.returncode
    except (OSError, ValueError) as error:
        print(f"v5-cmake: {error}", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
