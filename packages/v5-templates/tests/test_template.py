import tomllib
from pathlib import Path

import pytest
from v5_templates import Template, TemplateKind


def test_shared_and_platform_prefixes(tmp_path: Path) -> None:
    destination = tmp_path / "Drive-Base"
    template = Template(
        TemplateKind.LIBRARY, destination, toolchain="cross-cc", host_toolchain="host-cc", platform="example"
    )
    shared = template.render_shared()
    assert destination / "cmake/Drive-Base.cmake" in shared
    assert destination / "pixi.toml" in shared
    environments = tomllib.loads((destination / "pixi.toml").read_text())["environments"]
    assert "cross-cc" in environments["example"]["dependencies"]
    assert "host-cc" in environments["host"]["dependencies"]

    prefix = tmp_path / "project prefix"
    source = prefix / "share/v5-templates/example/library/src"
    source.mkdir(parents=True)
    (source / "{{name}}.cpp").write_text("namespace {{identifier}} {}  // {{package}}")
    written = template.render_platform(prefix=prefix)
    assert written == {destination / "src/Drive-Base.cpp"}
    assert (destination / "src/Drive-Base.cpp").read_text() == "namespace Drive_Base {}  // drive-base"


def test_portable_library(tmp_path: Path) -> None:
    destination = tmp_path / "Base-Units"
    template = Template(TemplateKind.LIBRARY, destination, toolchain="cross-cc", host_toolchain="host-cc")
    written = template.render_shared()
    assert destination / "include/Base-Units/Base-Units.hpp" in written
    assert destination / "recipe/recipe.yaml" in written
    assert destination / ".gitignore" in written
    assert template.render_platform() == set()


def test_preserves_binary_files(tmp_path: Path) -> None:
    source = tmp_path / "share/v5-templates/v5-templates/project"
    source.mkdir(parents=True)
    content = b"\0{{name}}"
    (source / "asset.bin").write_bytes(content)
    root = tmp_path / "MyBot"
    template = Template(TemplateKind.PROJECT, root, toolchain="cross-cc", host_toolchain="host-cc", platform="example")
    template.render_shared(prefix=tmp_path)
    assert (root / "asset.bin").read_bytes() == content


def test_missing_template(tmp_path: Path) -> None:
    template = Template(
        TemplateKind.PROJECT, tmp_path / "robot", toolchain="cross-cc", host_toolchain="host-cc", platform="example"
    )
    with pytest.raises(ValueError, match="no installed project template"):
        template.render_shared(prefix=tmp_path)


def test_project_requires_a_platform(tmp_path: Path) -> None:
    with pytest.raises(ValueError, match="requires a platform"):
        Template(TemplateKind.PROJECT, tmp_path / "robot", toolchain="cross-cc", host_toolchain="host-cc")
