from unittest.mock import Mock

import pytest
from pixi_v5 import project


def test_exec_pixi_quotes_windows_arguments(tmp_path, monkeypatch):
    windows = Mock()
    windows.name = "nt"
    windows.execvp.side_effect = SystemExit
    monkeypatch.setattr(project, "os", windows)
    root = tmp_path / "Team Project"

    with pytest.raises(SystemExit):
        project.exec_pixi(root, "run", "v5gdb", "robot example.elf")

    windows.execvp.assert_called_once_with(
        "pixi", ["pixi", "run", "--manifest-path", f'"{root / "pixi.toml"}"', "v5gdb", '"robot example.elf"']
    )
