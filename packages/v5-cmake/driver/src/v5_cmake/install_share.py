"""Install package-owned files in a shared namespace."""

import argparse
import os
from pathlib import Path
import shutil


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("install-share", help="install files under $PREFIX/share/<namespace>/$PKG_NAME")
    parser.add_argument("namespace", help="shared directory name, such as v5-docs")
    parser.add_argument("source", type=Path, help="file or directory whose contents to install")
    parser.add_argument("--destination", type=Path, default=Path(),
                        help="subdirectory relative to share/<namespace>/$PKG_NAME")
    parser.set_defaults(run=run)


def run(args: argparse.Namespace) -> int:
    prefix = os.environ.get("PREFIX")
    package = os.environ.get("PKG_NAME")
    if not prefix or not package:
        raise ValueError("install-share requires PREFIX and PKG_NAME")
    
    if args.destination.is_absolute():
        raise ValueError("--destination must be a relative path")

    destination = Path(prefix, "share", args.namespace, package, args.destination)
    if args.source.is_dir():
        shutil.copytree(args.source, destination, dirs_exist_ok=True)
    else:
        destination.mkdir(parents=True, exist_ok=True)
        shutil.copy(args.source, destination)
    
    return 0
