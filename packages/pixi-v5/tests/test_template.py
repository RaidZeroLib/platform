import pytest
from pixi_v5.template import Template


async def test_render_template(tmp_path):
    source = tmp_path / "share/v5-templates/pros/project"
    source.mkdir(parents=True)
    (source / "{{name}}").mkdir()
    (source / "empty").mkdir()
    script = source / "{{name}}/{{package}}.sh"
    script.write_text("echo {{name}}")
    script.chmod(0o755)
    (source / ".hidden").write_bytes(b"\0{{name}}")
    root = tmp_path / "robot"
    template = Template("project", root, {"name": "MyBot", "package": "mybot"})
    await template.copy_from(tmp_path, "pros")
    assert (root / "empty").is_dir()
    assert (root / ".hidden").read_bytes() == b"\0{{name}}"
    assert (root / "MyBot/mybot.sh").read_text() == "echo MyBot"
    assert (root / "MyBot/mybot.sh").stat().st_mode == script.stat().st_mode


async def test_missing_template(tmp_path):
    with pytest.raises(ValueError, match="no installed project template"):
        await Template("project", tmp_path / "robot", {}).copy_from(tmp_path, "v5-templates")
