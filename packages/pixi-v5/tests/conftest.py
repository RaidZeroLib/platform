import json
from types import SimpleNamespace

import pytest
from pixi_v5 import project


@pytest.fixture
def pixi(tmp_path, monkeypatch):
    """Record Pixi commands and supply the project environment prefix."""
    mock = SimpleNamespace(commands=[], project_prefix=tmp_path / "ゆっくりしていってね ！！！")

    async def run(root, command, *args, capture=False):
        mock.commands.append([command, *args])
        if capture:
            return json.dumps({"environment_variables": {"CONDA_PREFIX": str(mock.project_prefix)}}).encode()
        return b""

    monkeypatch.setattr(project, "pixi", run)
    return mock


@pytest.fixture
def manifest(tmp_path, monkeypatch):
    (tmp_path / "CMakeLists.txt").touch()
    subdir = tmp_path / "src"
    subdir.mkdir()
    monkeypatch.chdir(subdir)
    path = tmp_path / "pixi.toml"
    path.write_text("""
[workspace]
name = "MyBot"
[tool.v5.program.robot]
environment = "pros"
""")
    return path
