import re
import shutil
import sys
from dataclasses import dataclass
from enum import StrEnum, auto
from pathlib import Path


class TemplateKind(StrEnum):
    PROJECT = auto()
    LIBRARY = auto()


@dataclass(frozen=True)
class Template:
    kind: TemplateKind
    destination: Path
    toolchain: str
    host_toolchain: str
    platform: str | None = None

    def __post_init__(self) -> None:
        if not re.fullmatch(r"[A-Za-z][A-Za-z0-9_-]*", self.destination.name):
            raise ValueError(f"'{self.destination.name}' is not a valid name: use letters, digits, '-' and '_'")
        if self.kind is TemplateKind.PROJECT and self.platform is None:
            raise ValueError("a robot project requires a platform")
        if self.platform in {"host", "default"}:
            raise ValueError(f"reserved environment name {self.platform!r}")
        if self.platform == self.toolchain:
            raise ValueError("platform and toolchain must be different packages")
        for package in (self.toolchain, self.host_toolchain, self.platform):
            if package is not None and not re.fullmatch(r"[a-z0-9][a-z0-9_-]*", package):
                raise ValueError(f"invalid package name {package!r}")

    def render_shared(self, *, prefix: Path | None = None) -> set[Path]:
        """Render the shared files from the given prefix or sys.prefix and return the paths written."""
        folder = "library-host" if self.platform is None else self.kind.value
        return self._render(prefix, "v5-templates", folder)

    def render_platform(self, *, prefix: Path | None = None) -> set[Path]:
        """Overlay platform files from the given prefix or sys.prefix and return the paths written."""
        if self.platform is None:
            return set()
        return self._render(prefix, self.platform, self.kind.value)

    def _render(self, prefix: Path | None, package: str, folder: str) -> set[Path]:
        source = (prefix or Path(sys.prefix)) / "share" / "v5-templates" / package / folder
        if not source.is_dir():
            raise ValueError(f"{package} has no installed {folder} template at {source}")

        name = self.destination.name
        placeholders = {
            "name": name,
            "identifier": name.replace("-", "_"),
            "package": name.lower(),
            "toolchain": self.toolchain,
            "host_toolchain": self.host_toolchain,
        }
        if self.platform is not None:
            placeholders["platform"] = self.platform

        def substitute(text: str) -> str:
            for key, value in placeholders.items():
                text = text.replace("{{" + key + "}}", value)
            return text

        written: set[Path] = set()
        self.destination.mkdir(parents=True, exist_ok=True)
        for entry in sorted(source.rglob("*")):
            path = self.destination / substitute(str(entry.relative_to(source)))
            if entry.is_symlink() or path.is_symlink() or not (entry.is_file() or entry.is_dir()):
                raise ValueError(f"unsupported template entry: {entry}")

            if entry.is_dir():
                path.mkdir(exist_ok=True)
                continue

            content = entry.read_bytes()
            if b"\0" not in content:
                try:
                    content = substitute(content.decode()).encode()
                except UnicodeDecodeError:
                    pass
            path.write_bytes(content)
            shutil.copymode(entry, path)
            written.add(path)

        return written
