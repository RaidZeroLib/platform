"""Create, build and test real projects using the packages in output/."""

import subprocess
from pathlib import Path

import pytest

CHANNEL = (Path(__file__).resolve().parents[1] / "output").as_uri()


def run(*args, cwd):
    result = subprocess.run(args, cwd=cwd, text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    assert result.returncode == 0, f"{subprocess.list2cmdline(args)} exited {result.returncode}\n{result.stdout}"


@pytest.mark.parametrize(
    "kind, name, program, options",
    [
        pytest.param("project", "Robot", "Robot", (), id="robot"),
        pytest.param("library", "Timer", "Timer-example", ("--platform", "pros"), id="pros-library"),
        pytest.param("library", "Base-Units", None, (), id="portable-library"),
    ],
)
def test_generated_project(tmp_path, kind, name, program, options):
    root = tmp_path / name
    run("pixi", "v5", "new", kind, name, "-c", CHANNEL, *options, cwd=tmp_path)
    if program:
        run("pixi", "v5", "build", program, cwd=root)
    run("pixi", "run", "test", cwd=root)
