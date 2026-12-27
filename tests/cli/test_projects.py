"""Exercise the installed CLI and generated projects against the local channel."""

from pathlib import Path

import pytest

CHANNEL = (Path(__file__).resolve().parents[2] / "output").as_uri()


@pytest.mark.parametrize("kind, name, program, options", [
    pytest.param("project", "Robot", "Robot", (), id="robot"),
    pytest.param("library", "Timer", "Timer-example", ("--platform", "pros"), id="pros-library"),
    pytest.param("library", "Units", None, (), id="portable-library"),
])
def test_generated_project(tmp_path, command, kind, name, program, options):
    root = tmp_path / name
    command("pixi", "v5", "new", kind, name, "-c", CHANNEL, *options)
    if program:
        command("pixi", "v5", "build", program, cwd=root)
    command("pixi", "run", "test", cwd=root)
