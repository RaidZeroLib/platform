import argparse
import re
import sys
from pathlib import Path

from rich.text import Text

from pixi_v5 import project
from pixi_v5.template import Template
from pixi_v5.ui import console


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("new", help="create a robot project or a library")

    kinds = parser.add_subparsers(dest="kind", required=True)
    for kind, default in (("project", "pros"), ("library", None)):
        sub = kinds.add_parser(kind, help=f"create a {kind}")
        sub.add_argument("path", type=Path, help="folder to create, named after the project")
        sub.add_argument("-p", "--platform", default=default, help=f"default: {default or 'portable'}")
        sub.add_argument("-t", "--toolchain", default="v5-gcc")
        sub.add_argument("--host-toolchain", default="v5-host-gcc", help="compiler package for host tests")
        sub.add_argument("-c", "--channel", action="append", default=[], help="prepend a package channel (repeatable)")

    parser.set_defaults(run=run)


async def run(args: argparse.Namespace) -> int:
    if not is_valid_destination(args.path):
        raise ValueError(f"{args.path} is not empty")

    target = args.path.resolve()
    name = target.name
    if not re.fullmatch(r"[A-Za-z][A-Za-z0-9_-]*", name):
        raise ValueError(f"'{name}' is not a valid name: use letters, digits, '-' and '_'")

    placeholders = {
        "name": name,
        "package": name.lower(),
        **package_placeholders(args.host_toolchain, args.platform, args.toolchain),
    }
    kind = args.kind if args.platform else "library-host"
    environment = args.platform or "host"

    template = Template(kind, target, placeholders, args.channel)
    await template.copy_from(Path(sys.prefix), "v5-templates")

    if args.platform:
        prefix = await project.get_environment_prefix(target, environment)
        await template.copy_from(prefix, args.platform)

    await project.pixi(target, "run", "-e", environment, "v5-cmake", "configure")

    next_command = {"project": f"v5 build {name}", "library": f"v5 build {name}-example", "library-host": "run test"}
    console.print(
        Text("Created", "success"),
        Text(name, "identifier"),
        "in",
        Text(f"{args.path}.", "secondary"),
        f"Run pixi {next_command[kind]} there.",
        soft_wrap=True,
    )
    return 0


def is_valid_destination(path: Path) -> bool:
    if path.is_symlink():
        return False

    root = path.resolve()
    if not root.exists():
        return True

    if not root.is_dir():
        return False

    if any(root.iterdir()):
        return False

    return True


def package_placeholders(host_toolchain: str, platform: str | None, toolchain: str) -> dict[str, str]:
    packages = {"host_toolchain": host_toolchain}
    if platform is not None:
        if platform in {"host", "default"}:
            raise ValueError(f"reserved environment name {platform!r}")
        if platform == toolchain:
            raise ValueError("platform and toolchain must be different packages")

        packages.update(platform=platform, toolchain=toolchain)

    for package in packages.values():
        if not re.fullmatch(r"[a-z0-9][a-z0-9_-]*", package):
            raise ValueError(f"invalid package name {package!r}")

    return packages
