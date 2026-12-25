"""Parse and dispatch v5-cmake commands."""

import argparse
import subprocess
import sys

from . import build, check_library, configure, install, install_share, test


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(prog="v5-cmake")
    commands = parser.add_subparsers(required=True)
    configure.add_parser(commands)
    build.add_parser(commands)
    test.add_parser(commands)
    install.add_parser(commands)
    install_share.add_parser(commands)
    check_library.add_parser(commands)

    args = parser.parse_args(argv)
    try:
        return args.run(args)
    except subprocess.CalledProcessError as error:
        return error.returncode if error.returncode > 0 else 128 - error.returncode
    except (OSError, ValueError) as error:
        print(f"v5-cmake: {error}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    sys.exit(main())
