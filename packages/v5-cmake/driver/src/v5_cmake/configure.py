import argparse

from . import project


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("configure", help="configure a host or V5 build")
    parser.add_argument("--mode", choices=("v5", "host"),
                        help="default: V5 if the environment has a V5 toolchain, otherwise host")
    project.add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    project.configure(args.mode, args.definitions)
    return 0
