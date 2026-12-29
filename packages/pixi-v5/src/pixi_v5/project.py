import asyncio
import json
import os
import signal
import subprocess
from contextlib import suppress
from pathlib import Path
from typing import NoReturn


def root() -> Path:
    """Find the nearest V5 project containing the current directory."""
    start = Path.cwd()
    for folder in (start, *start.parents):
        if (folder / "pixi.toml").is_file() and (folder / "CMakeLists.txt").is_file():
            return folder
    raise ValueError("not inside a V5 project")


def _pixi_argv(root: Path, command: str, *args: str) -> list[str]:
    return ["pixi", command, "--manifest-path", str((root / "pixi.toml").resolve()), *args]


def exec_pixi(root: Path, command: str, *args: str) -> NoReturn:
    """Replace the CLI so the foreground command handles Ctrl+C directly."""
    argv = _pixi_argv(root, command, *args)
    if os.name == "nt":
        # The Windows exec runtime joins arguments with spaces without quoting them.
        argv = [subprocess.list2cmdline([arg]) for arg in argv]
    os.execvp("pixi", argv)


async def pixi(root: Path, command: str, *args: str, capture: bool = False) -> bytes:
    """Run Pixi in the project workspace."""
    argv = _pixi_argv(root, command, *args)
    process = await asyncio.create_subprocess_exec(
        *argv,
        cwd=root,
        stdout=asyncio.subprocess.PIPE if capture else None,
        start_new_session=os.name == "posix",
    )

    try:
        stdout, _ = await process.communicate()
    except asyncio.CancelledError:
        await _stop_process_tree(process)
        raise

    if process.returncode:
        raise subprocess.CalledProcessError(process.returncode, argv, output=stdout)

    return stdout or b""


async def _stop_process_tree(process: asyncio.subprocess.Process) -> None:
    """Stop Pixi and its build tools when the command is cancelled."""
    if process.returncode is not None:
        return

    with suppress(ProcessLookupError):
        if os.name == "posix":
            os.killpg(process.pid, signal.SIGTERM)
            try:
                async with asyncio.timeout(2):
                    await process.wait()
            except TimeoutError:
                os.killpg(process.pid, signal.SIGKILL)
        else:
            kill = await asyncio.create_subprocess_exec(
                "taskkill",
                "/PID",
                str(process.pid),
                "/T",
                "/F",
                stdout=asyncio.subprocess.DEVNULL,
                stderr=asyncio.subprocess.DEVNULL,
            )
            if await kill.wait():
                process.kill()

    await process.wait()


async def get_environment_prefix(root: Path, environment: str) -> Path:
    """Return the environment prefix. Pixi installs or updates the environment as needed."""
    output = await pixi(root, "shell-hook", "-e", environment, "--json", capture=True)
    prefix = Path(json.loads(output)["environment_variables"].get("CONDA_PREFIX", ""))
    if not prefix.is_absolute():
        raise ValueError(f"could not locate the Pixi prefix for {environment}")
    return prefix
