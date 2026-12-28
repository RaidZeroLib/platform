import json
import os
import shutil
from pathlib import Path

FIXTURES = Path(__file__).resolve().parent


def test_host_driver_lto_and_independent_library_check(tmp_path, command):
    source = tmp_path / "host project"
    shutil.copytree(FIXTURES / "host", source)
    manifest = source / "pixi.toml"
    manifest.touch()
    env = dict(
        os.environ,
        PIXI_PROJECT_MANIFEST=str(manifest),
        PIXI_ENVIRONMENT_NAME="host",
        CMAKE_TOOLCHAIN_FILE=str(source / "foreign-toolchain.cmake"),
    )
    build = source / "build/host"
    command(
        "v5-cmake",
        "configure",
        "-DCMAKE_CXX_FLAGS=-flto -flto-partition=max",
        "-DNAME=first",
        "-DNAME:STRING=second; x=y",
        cwd=source,
        env=env,
    )
    cache = build / "CMakeCache.txt"
    assert "v5-host-toolchain/v5-host-gcc.cmake" in cache.read_text()
    assert "BUILD_TESTING:BOOL=OFF" in cache.read_text()
    assert not (build / "CTestTestfile.cmake").exists()
    command("v5-cmake", "test", cwd=source, env=env)
    command("v5-cmake", "configure", cwd=source, env=env)
    assert "BUILD_TESTING:BOOL=ON" in cache.read_text()
    assert "NAME:STRING=second; x=y" in cache.read_text()
    commands = json.loads((build / "compile_commands.json").read_text())
    assets = next(entry["command"] for entry in commands if entry["file"].endswith("counter-assets.cpp"))
    assert "-fno-lto" in assets
    command("v5-cmake", "test", "-R", "^missing-test$", cwd=source, env=env, fails_with="No tests were found")

    installed = tmp_path / "host install"
    command("v5-cmake", "install", "counter", cwd=source, env=dict(env, PREFIX=str(installed)))
    assert (installed / "include/public/value.hpp").is_file()
    # Other packages can install files in the same directory.
    (installed / "include/counter/unrelated.hpp").write_text('#error "not part of counter"')
    config = installed / "share/cmake/counter/counterConfig.cmake"
    with config.open("a") as file:
        file.write("""
if(NOT V5_TOOLCHAIN AND DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    message(FATAL_ERROR "The host consumer inherited CMAKE_TOOLCHAIN_FILE")
endif()
""")
    command("v5-cmake", "check-library", "--prefix", installed, "counter", env=env)
    command("v5-cmake", "check-library", "--prefix", installed, "missing", fails_with="missingConfig.cmake")
    ordinary = installed / "share/cmake/ordinary/ordinaryConfig.cmake"
    ordinary.parent.mkdir(parents=True)
    ordinary.write_text("add_library(ordinary INTERFACE IMPORTED)")
    command("v5-cmake", "install", "ordinary", "--prefix", installed, cwd=source, fails_with="did not install")
    command(
        "v5-cmake",
        "check-library",
        "--prefix",
        installed,
        "ordinary",
        fails_with="does not provide a v5_library target",
    )
