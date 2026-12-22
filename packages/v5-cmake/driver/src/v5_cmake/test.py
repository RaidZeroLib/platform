import argparse

from . import cmake
from .configure import configure


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("test", help="build and run host tests")
    parser.add_argument("-R", dest="tests_regex", help="select tests by name")
    parser.add_argument("-L", dest="label_regex", help="select tests by label")
    cmake.add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    configured = configure(args.definitions, testing=True)
    configured.build()
    options = ["--test-dir", str(configured.build_dir), "--output-on-failure", "--no-tests=error"]
    for flag, value in (("-R", args.tests_regex), ("-L", args.label_regex)):
        if value is not None:
            options.extend((flag, value))
    configured.run_tool("ctest", *options)
    return 0
