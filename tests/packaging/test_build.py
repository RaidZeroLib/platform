"""Exercise incremental builds using two tiny local packages."""

import subprocess
import sys
from pathlib import Path

DRIVER = Path(__file__).resolve().parents[2] / "scripts/build.py"


def run(root: Path, *args: str, fails: bool = False) -> str:
    result = subprocess.run([sys.executable, DRIVER, *args], cwd=root,
                            stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
    assert (result.returncode != 0) == fails, result.stdout
    return result.stdout


def test_rejects_rattler_flags(tmp_path: Path) -> None:
    error = run(tmp_path, "cache-consumer", "--skip-existing", "local", fails=True)
    assert "--skip-existing" in error
    assert not (tmp_path / "output").exists()


def test_incremental_build(tmp_path: Path) -> None:
    root = tmp_path
    (root / "LICENSE").touch()
    (root / "pixi.lock").touch()
    dep = root / "packages" / "dep"
    client = root / "packages" / "client"
    dep.mkdir(parents=True)
    client.mkdir()
    (dep / "recipe.yaml").write_text("""\
package:
  name: cache-dependency
  version: "1"
build:
  noarch: generic
  script: mkdir -p "$PREFIX/share" && cp "$RECIPE_DIR/data" "$PREFIX/share/data"
""")
    (client / "recipe.yaml").write_text("""\
package:
  name: cache-consumer
  version: "1"
build:
  noarch: generic
  script: mkdir -p "$PREFIX/share" && cp "$PREFIX/share/data" "$PREFIX/share/copy"
requirements:
  host: [cache-dependency]
tests:
  - script: grep -q good "$PREFIX/share/copy" || (echo stale-input-check && exit 1)
""")

    data = dep / "data"
    data.write_text("good")
    run(root)
    archive = next((root / "output/noarch").glob("cache-consumer-*.conda"))
    modified = archive.stat().st_mtime_ns
    (root / "pixi.lock").write_text("# Unrelated workspace change\n")
    run(root, "cache-consumer")
    assert archive.stat().st_mtime_ns == modified

    data.write_text("oops")
    for _ in range(2):
        assert "stale-input-check" in run(root, "cache-consumer", fails=True)
    data.write_text("good")
    run(root)
    assert archive.is_file()
