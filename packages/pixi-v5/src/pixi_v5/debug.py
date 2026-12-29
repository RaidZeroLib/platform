import argparse
import shutil
from pathlib import Path
from typing import NoReturn

from pixi_v5 import ports, project
from pixi_v5.program import Program


def add_parser(commands: argparse._SubParsersAction) -> None:
    parser = commands.add_parser("debug", help="attach GDB to a running program over USB")
    parser.add_argument("program", help="registered program whose ELF supplies debug symbols")
    parser.add_argument("v5gdb_args", metavar="-- v5gdb options", nargs="*", help="options passed to v5gdb")
    parser.set_defaults(run=run)


async def run(args: argparse.Namespace) -> NoReturn:
    program = Program.load(args.program)
    if not program.elf.is_file():
        raise ValueError(f"missing {program.elf.name}. Build and upload {args.program} before debugging")

    devices = ports.find_devices()
    if len(devices) != 1 or devices[0].wireless:
        raise ValueError("debugging requires exactly one V5 Brain over USB. Disconnect other V5 devices")

    async with devices[0].connect() as connection:
        if not 1 <= (await connection.system_info()).current_program <= 8:
            raise ValueError("no user program is running on the Brain")

    prefix = await project.get_environment_prefix(program.root, program.environment)
    executable = shutil.which("v5gdb", path=str(prefix / "bin"))
    if executable is None or Path(executable).parent != prefix / "bin":
        raise ValueError(f"v5gdb is not installed. Add it to the {program.environment} environment in pixi.toml")

    sources = prefix / "share" / "v5-sources"
    source_args = [
        f"--client-arg=--directory={directory.as_posix()}"
        for directory in sorted(sources.glob("*"))
        if directory.is_dir()
    ]

    project.exec_pixi(
        program.root,
        "run",
        "-e",
        program.environment,
        "v5gdb",
        "--user-io",
        "raw",
        *source_args,
        program.elf.as_posix(),
        *args.v5gdb_args,
    )
