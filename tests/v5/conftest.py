from pathlib import Path
import sys

import pytest


@pytest.fixture
def configure(command):
    toolchain = Path(sys.prefix) / "share/v5-toolchain/toolchain.cmake"

    def run(source, build, *options, fails_with=None):
        command("cmake", "-S", source, "-B", build, "-G", "Ninja",
                f"-DCMAKE_PREFIX_PATH={sys.prefix}", "--toolchain", toolchain,
                *options, fails_with=fails_with)

    return run
