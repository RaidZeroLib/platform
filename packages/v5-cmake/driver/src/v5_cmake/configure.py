"""Configure a persistent build in the active Pixi workspace."""

import argparse
import os
from pathlib import Path
import re

from .clangd import merge_compile_commands
from .cmake import Build, add_definitions


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("configure", help="configure a host or V5 build")
    add_definitions(parser)
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    configure(args.definitions)
    return 0


def configure(definitions: list[str], *, testing: bool = False, require_v5: bool = False) -> Build:
    manifest = os.environ.get("PIXI_PROJECT_MANIFEST")
    environment = os.environ.get("PIXI_ENVIRONMENT_NAME", "")
    if not manifest or not re.fullmatch(r"[A-Za-z0-9_][A-Za-z0-9_-]*", environment):
        raise ValueError("run v5-cmake in a Pixi workspace with 'pixi run -e <environment>'")
    root = Path(manifest).resolve().parent
    project = Build(root, root / "build" / environment)
    project.configure(definitions, testing=testing, require_v5=require_v5)
    merge_compile_commands(project.build_dir.parent)
    return project
