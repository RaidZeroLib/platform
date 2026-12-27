"""Build and test packages in the local channel."""

import argparse
import hashlib
import json
import shutil
import subprocess
import sys
from collections.abc import Iterator, Sequence
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from tempfile import TemporaryDirectory

from filelock import FileLock

OUTPUT = Path("output")
STATE = OUTPUT / ".fingerprints.json"


def command(recipes: Sequence[Path], target: str | None = None) -> list[str]:
    cmd = ["rattler-build", "build", "--output-dir", str(OUTPUT)]
    for recipe in recipes:
        cmd.extend(["-r", str(recipe)])
    if target:
        cmd.extend(["--up-to", target])
    return cmd


def render(recipes: Sequence[Path], target: str | None = None) -> Iterator[tuple[str, Path]]:
    result = subprocess.check_output([*command(recipes, target), "--render-only", "--quiet"])
    for item in json.loads(result):
        recipe = item["recipe"]
        package = recipe["package"]
        filename = f"{package['name']}-{package['version']}-{recipe['build']['string']}.conda"
        yield package["name"], OUTPUT / item["build_configuration"]["target_platform"] / filename


def checksum(path: Path) -> str:
    with path.open("rb") as file:
        return hashlib.file_digest(file, "sha256").hexdigest()


def fingerprints(recipes: Sequence[Path], license_file: Path) -> dict[str, str]:
    metadata = json.loads(Path(sys.prefix, "conda-meta", "pixi").read_text())
    shared = [checksum(license_file), metadata["environment_lock_file_hash"], checksum(Path(__file__))]

    def sources(recipe: Path) -> dict[str, str]:
        root = recipe.parent
        digest = hashlib.sha256()
        for path in sorted(root.rglob("*")):
            if path.is_file():
                digest.update(bytes(path.relative_to(root)) + b"\0")
                digest.update(path.stat().st_mode.to_bytes(4, "big"))
                digest.update(bytes.fromhex(checksum(path)))
        # A single recipe can own several package names and build variants.
        return {name: digest.hexdigest() for name, _ in render([recipe])}

    def fingerprint(name: str) -> str:
        # Let Rattler include transitive dependencies and test requirements.
        inputs = {dep: keys[dep] for dep, _ in render(recipes, name)}
        return hashlib.sha256(json.dumps([shared, inputs], sort_keys=True).encode()).hexdigest()

    with ThreadPoolExecutor(4) as pool:
        keys = {name: key for group in pool.map(sources, recipes) for name, key in group.items()}
        return dict(zip(keys, pool.map(fingerprint, keys)))


def save(entries: dict[str, list[str]]) -> None:
    temporary = STATE.with_suffix(".tmp")
    temporary.write_text(json.dumps(entries, indent=2))
    temporary.replace(STATE)


def build(root: Path, target: str | None) -> None:
    recipes = sorted(root.glob("packages/*/recipe.yaml"))
    keys = fingerprints(recipes, root / "LICENSE")
    expected = {path: keys[name] for name, path in render(recipes)}
    selected = [path for _, path in render(recipes, target)] if target else list(expected)
    previous: dict[str, list[str]] = json.loads(STATE.read_text()) if STATE.exists() else {}
    valid: dict[str, list[str]] = {}

    # Remove stale archives before indexing. Overwriting a same-sized archive
    # can otherwise leave its old checksum in the channel index.
    directories = {path.parent for path in expected} | {Path(path).parent for path in previous}
    for directory in directories:
        for path in directory.glob("*.conda"):
            entry = previous.get(str(path))
            if not entry and path.stem.rsplit("-", 2)[0] not in keys:
                continue
            if entry and entry[0] == expected.get(path) and entry[1] == checksum(path):
                valid[str(path)] = entry
            else:
                path.unlink()
                (directory / "repodata.json").unlink(missing_ok=True)

    save(valid)
    subprocess.run([*command(recipes, target), "--skip-existing", "local"], check=True)

    # A failed test can leave an archive behind. Trust it only after success.
    for path in selected:
        if str(path) not in valid:
            valid[str(path)] = [expected[path], checksum(path)]
    save(valid)


def main() -> None:
    parser = argparse.ArgumentParser(prog="pixi run build", description=__doc__)
    parser.add_argument("package", nargs="?", help="build only this package and its local dependencies")
    args = parser.parse_args()

    OUTPUT.mkdir(exist_ok=True)
    with FileLock(OUTPUT / ".build.lock"), TemporaryDirectory() as tmp:
        # Build the exact files we fingerprint, even when editing during a build.
        root = Path(tmp)
        shutil.copy("LICENSE", root)
        shutil.copytree("packages", root / "packages",
                        ignore=shutil.ignore_patterns("__pycache__", ".pytest_cache", "*.egg-info"))
        build(root, args.package)


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as error:
        sys.exit(error.returncode)
