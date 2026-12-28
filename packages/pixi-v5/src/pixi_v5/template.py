"""Render shared and platform-specific starter files."""

import shutil
from collections.abc import Sequence
from dataclasses import dataclass
from pathlib import Path

from pixi_v5 import project


@dataclass(frozen=True)
class Template:
    kind: str
    target: Path
    placeholders: dict[str, str]
    channels: Sequence[str] = ()

    async def copy_from(self, prefix: Path, package: str) -> None:
        """Copy starter files and prepend custom channels if this package supplies the manifest."""
        source = prefix / "share" / "v5-templates" / package / self.kind
        if not source.is_dir():
            raise ValueError(f"{package} has no installed {self.kind} template at {source}")

        self.target.mkdir(parents=True, exist_ok=True)
        for entry in sorted(source.rglob("*")):
            destination = self.target / self._substitute(str(entry.relative_to(source)))
            if entry.is_symlink() or destination.is_symlink() or not (entry.is_file() or entry.is_dir()):
                raise ValueError(f"unsupported template entry: {entry}")

            if entry.is_dir():
                destination.mkdir(exist_ok=True)
                continue

            content = entry.read_bytes()
            if b"\0" not in content:
                try:
                    content = self._substitute(content.decode()).encode()
                except UnicodeDecodeError:
                    pass
            destination.write_bytes(content)
            shutil.copymode(entry, destination)

        if self.channels and (source / "pixi.toml").is_file():
            await project.pixi(self.target, "workspace", "channel", "prepend", "--no-install", "--", *self.channels)

    def _substitute(self, text: str) -> str:
        for key, value in self.placeholders.items():
            text = text.replace("{{" + key + "}}", value)
        return text
