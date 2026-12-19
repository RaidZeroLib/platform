import argparse

from . import project


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("configure", help="configure a host or V5 build")
    parser.add_argument("--mode", required=True, choices=("v5", "host"))
    project.add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    project.configure(args.mode, args.definitions)
    return 0
