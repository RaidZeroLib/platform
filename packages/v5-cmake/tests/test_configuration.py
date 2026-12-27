"""Check CMake configuration errors without enabling a compiler."""

from pathlib import Path
import subprocess
import sys

import pytest

TESTS = Path(__file__).resolve().parent


@pytest.mark.parametrize("case, diagnostic", [
    ("bare-sources", "was given src: name sources with SOURCES"),
    ("empty-keyword", "has SOURCES with nothing after it"),
    ("missing-source", "has SOURCES src/typo, which doesn't exist"),
    ("library-link-options", "v5_link_options(mistake) is for programs and tests"),
    ("missing-bare-library", "links missing_library, which isn't a target"),
    ("header-only-asset", "has ASSETS but no SOURCES"),
    ("added-source", "extra.cpp, which doesn't ship with it"),
    ("asset-outside", "has ASSETS ../test_configuration.py, which is outside the project"),
    ("asset-same-name", "assets static/data.txt and static/mistake/data.txt, both named data.txt"),
    ("headers-escape", "has HEADERS include/../../test_configuration.py, which is outside the project"),
    ("package-file-collision", "to share/mistake/CMakeLists.txt, already claimed by mistake"),
    ("project-target", "links helper, which a team's project won't have"),
    ("private-platform", "pass it as v5_library(mistake PLATFORM test::platform)"),
    ("shared-file", "to include/mistake/mistake.hpp, already claimed by mistake"),
    ("two-libraries", "give second its own file"),
])
def test_configuration_errors(tmp_path: Path, case: str, diagnostic: str) -> None:
    # The recipe copies only the tests, so CMake finds the installed modules there.
    result = subprocess.run(
        ["cmake", "-S", TESTS / "mistakes", "-B", tmp_path, "-G", "Ninja",
         f"-DCMAKE_PREFIX_PATH={TESTS.parent / 'cmake'};{sys.prefix}", f"-DMISTAKE={case}"],
        text=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
    )
    assert result.returncode != 0, result.stdout
    assert diagnostic in " ".join(result.stdout.split()), result.stdout
