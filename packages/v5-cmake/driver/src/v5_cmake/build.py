import argparse

from . import project


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("build", help="configure and build for V5")
    parser.add_argument("--target", help="CMake target to build")
    project.add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    configured = project.configure("v5", args.definitions)
    configured.build(args.target)
    return 0
