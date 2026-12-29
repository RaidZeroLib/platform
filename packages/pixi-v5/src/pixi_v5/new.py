import argparse
from pathlib import Path

from rich.text import Text
from v5_templates import Template, TemplateKind

from pixi_v5 import project
from pixi_v5.ui import console


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("new", help="create a robot project or a library")

    kinds = parser.add_subparsers(required=True)
    for kind in TemplateKind:
        default = "pros" if kind is TemplateKind.PROJECT else None
        sub = kinds.add_parser(kind.value, help=f"create a {kind}")
        sub.set_defaults(kind=kind)
        sub.add_argument("path", type=Path, help="folder to create, named after the project")
        sub.add_argument("-p", "--platform", default=default, help=f"default: {default or 'portable'}")
        sub.add_argument("-t", "--toolchain", default="v5-gcc")
        sub.add_argument("--host-toolchain", default="v5-host-gcc", help="compiler package for host tests")
        sub.add_argument("-c", "--channel", action="append", default=[], help="prepend a package channel (repeatable)")

    parser.set_defaults(run=run)


async def run(args: argparse.Namespace) -> int:
    if not is_valid_destination(args.path):
        raise ValueError(f"{args.path} is not empty")

    destination = args.path.resolve()
    template = Template(
        kind=args.kind,
        destination=destination,
        platform=args.platform,
        toolchain=args.toolchain,
        host_toolchain=args.host_toolchain,
    )

    async def prepend_channels(written: set[Path]) -> None:
        if args.channel and destination / "pixi.toml" in written:
            await project.pixi(destination, "workspace", "channel", "prepend", "--no-install", "--", *args.channel)

    await prepend_channels(template.render_shared())
    if template.platform:
        prefix = await project.get_environment_prefix(destination, template.platform)
        await prepend_channels(template.render_platform(prefix=prefix))

    await project.pixi(destination, "run", "-e", template.platform or "host", "v5-cmake", "configure")

    name = destination.name
    if template.kind is TemplateKind.PROJECT:
        next_command = f"v5 build {name}"
    elif template.platform:
        next_command = f"v5 build {name}-example"
    else:
        next_command = "run test"
    console.print(
        Text("Created", "success"),
        Text(name, "identifier"),
        "in",
        Text(f"{args.path}.", "secondary"),
        f"Run pixi {next_command} there.",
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
