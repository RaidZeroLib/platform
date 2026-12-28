"""Fast tests of the Python driver, without invoking a compiler."""

import json
import sys
from unittest.mock import Mock

import pytest
from v5_cmake import clangd, cli, cmake, configure


class TestCompilationDatabase:
    @pytest.fixture(autouse=True)
    def workspace(self, tmp_path):
        self.root = tmp_path / "v5 project"
        self.root.mkdir()
        self.build = self.root / "build"
        self.compiler = self.root / "a compiler"
        self.compiler.touch()
        self.source = self.root / "drive.cpp"
        self.source.touch()
        self.toolchain = self.root / "share/v5-toolchain/v5-gcc.cmake"
        self.toolchain.parent.mkdir(parents=True)
        self.host = self.root / "share/v5-host-toolchain/v5-host-gcc.cmake"
        self.host.parent.mkdir(parents=True)
        self.host.touch()
        self.toolchain.touch()

    def database(self, name, entries, toolchain=None, project=None):
        directory = self.build / name
        directory.mkdir(parents=True)
        cache = f"CMAKE_HOME_DIRECTORY:INTERNAL={project or self.root}\n"
        if toolchain:
            cache += f"CMAKE_TOOLCHAIN_FILE:FILEPATH={toolchain}\n"
        (directory / "CMakeCache.txt").write_text(cache)
        (directory / "compile_commands.json").write_text(json.dumps(entries))
        return directory

    def merged(self):
        clangd.merge_compile_commands(self.build)
        return json.loads((self.build / "compile_commands.json").read_text())

    def test_cross_priority_and_deterministic_deduplication(self):
        host = {"directory": str(self.root), "file": "./drive.cpp", "arguments": [str(self.compiler), "-DHOST"]}
        cross = dict(host, file=str(self.source), arguments=[str(self.compiler), "-DA"])
        later = dict(cross, arguments=[str(self.compiler), "-DZ"])
        self.database("a-host", [host], self.host)
        self.database("z-cross", [later], self.toolchain)
        self.database("b-cross", [later, cross], self.toolchain)
        assert self.merged() == [cross]
        assert self.merged() == [cross]

    def test_relative_sources_and_compiler_paths(self):
        entry = {
            "directory": str(self.root),
            "file": "./drive.cpp",
            "command": f'"./{self.compiler.name}" -c "./drive.cpp"',
        }
        self.database("host", [entry], project=f"{self.root.as_posix()}/")
        assert self.merged() == [entry]

    def test_ignores_stale_and_invalid_databases(self):
        valid = {"directory": str(self.root), "file": str(self.source), "arguments": [str(self.compiler), "-DVALID"]}
        self.database(
            "z-valid",
            [valid, dict(valid, file="deleted.cpp"), dict(valid, arguments=[str(self.root / "deleted-compiler")])],
        )
        self.database(
            "a-missing-toolchain",
            [dict(valid, arguments=[str(self.compiler), "-DSTALE"])],
            self.root / "deleted-toolchain.cmake",
        )
        self.database(
            "b-other-project",
            [dict(valid, arguments=[str(self.compiler), "-DOTHER"])],
            project=self.root / "old-checkout",
        )
        broken = self.database("c-invalid-json", [])
        (broken / "compile_commands.json").write_text("{")
        assert self.merged() == [valid]


class TestDriverArguments:
    @pytest.fixture(autouse=True)
    def workspace(self, tmp_path, monkeypatch):
        self.root = tmp_path / "v5 project"
        prefix = self.root / "pixi prefix"
        self.toolchain = prefix / "share/v5-toolchain/v5-gcc.cmake"
        self.toolchain.parent.mkdir(parents=True)
        self.toolchain.touch()
        monkeypatch.setattr(sys, "prefix", str(prefix))
        monkeypatch.setenv("PIXI_PROJECT_MANIFEST", str(self.root / "pixi.toml"))
        monkeypatch.setenv("PIXI_ENVIRONMENT_NAME", "demo")
        monkeypatch.setenv("CMAKE_TOOLCHAIN_FILE", "unrelated.cmake")
        monkeypatch.delenv("PREFIX", raising=False)
        monkeypatch.setattr(configure, "merge_compile_commands", Mock())
        self.run_process = Mock()
        monkeypatch.setattr(cmake.subprocess, "run", self.run_process)

    def test_configure_detects_installed_toolchain(self):
        assert cli.main(["configure"]) == 0
        assert str(self.toolchain) in self.run_process.call_args.args[0]
        self.toolchain.unlink()
        assert cli.main(["configure"]) == 0
        assert "--toolchain" not in self.run_process.call_args.args[0]
        assert cli.main(["build"]) == 1
        assert self.run_process.call_count == 2

    def test_host_provider_switch(self):
        self.toolchain.unlink()
        host = self.toolchain.parents[1] / "v5-host-toolchain"
        host.mkdir()
        old = host / "v5-host-gcc.cmake"
        current = host / "custom-clang.cmake"
        current.touch()
        cache = self.root / "build/demo/CMakeCache.txt"
        cache.parent.mkdir(parents=True)
        cache.write_text(f"CMAKE_TOOLCHAIN_FILE:FILEPATH={old}\n")
        assert cli.main(["test"]) == 0
        configure = self.run_process.call_args_list[0].args[0]
        assert "--fresh" in configure
        assert configure[configure.index("--toolchain") + 1] == str(current)
        assert cli.main(["build"]) == 1
        old.touch()
        assert cli.main(["configure"]) == 1

    def test_rejects_wrong_environment_before_configuring(self):
        assert cli.main(["test"]) == 1
        assert cli.main(["install", "demo"]) == 1
        self.run_process.assert_not_called()

    @pytest.mark.parametrize(
        "previous, current, fresh",
        [
            ("host", "host", False),
            ("host", "v5", True),
            ("v5", "host", True),
            ("v5", "v5", False),
            ("other.cmake", "v5", True),
        ],
    )
    def test_fresh_only_when_cached_toolchain_changes(self, previous, current, fresh):
        cache = self.root / "build/demo/CMakeCache.txt"
        cache.parent.mkdir(parents=True)
        toolchain = f"{self.toolchain.parent.as_posix()}/./{self.toolchain.name}"
        path = {"host": "", "v5": toolchain}.get(previous, previous)
        cache.write_text(f"CMAKE_TOOLCHAIN_FILE:FILEPATH={path}\n")
        if current == "host":
            self.toolchain.unlink()
        assert cli.main(["configure"]) == 0
        assert ("--fresh" in self.run_process.call_args.args[0]) == fresh

    def test_build_forwards_definitions_intact_and_in_order(self):
        flags = ["-Duser label=ok", "-DNAME=first", "-DNAME:STRING=second; x=y", "-DLOG=ON"]
        assert cli.main(["build", *flags]) == 0
        configure, compile = self.run_process.call_args_list
        assert configure.args[0][-len(flags) :] == flags
        assert configure.args[0][0] == "cmake"
        assert not any(arg.startswith("-DCMAKE_MAKE_PROGRAM") for arg in configure.args[0])
        assert str(self.toolchain) in configure.args[0]
        assert compile.args[0] == ["cmake", "--build", str(self.root / "build/demo")]
        for call in (configure, compile):
            assert "CMAKE_TOOLCHAIN_FILE" not in call.kwargs["env"]

    def test_program_requires_both_nonempty_artifacts(self, capsys):
        folder = self.root / "build/demo/programs"
        folder.mkdir(parents=True)
        elf = folder / "robot.elf"
        binary = folder / "robot.bin"
        binary.touch()
        assert cli.main(["build", "robot"]) != 0
        assert str(elf) in capsys.readouterr().err
        elf.write_bytes(b"artifact")
        assert cli.main(["build", "robot"]) != 0
        assert str(binary) in capsys.readouterr().err
        binary.write_bytes(b"artifact")
        assert cli.main(["build", "robot"]) == 0
        assert self.run_process.call_args.args[0][-2:] == ["--target", "v5-bin-robot"]

    def test_test_forwards_filters_to_ctest_only(self):
        self.toolchain.unlink()
        assert cli.main(["test", "-R", "counter|drive", "-L", "host tests"]) == 0
        configure, compile, ctest = self.run_process.call_args_list
        assert "-DBUILD_TESTING:BOOL=ON" in configure.args[0]
        assert "--toolchain" not in configure.args[0]
        assert "-R" not in configure.args[0]
        assert "-L" not in compile.args[0]
        assert ctest.args[0][-4:] == ["-R", "counter|drive", "-L", "host tests"]
        assert ctest.args[0][0] == "ctest"
        assert "--no-tests=error" in ctest.args[0]
        assert "CMAKE_TOOLCHAIN_FILE" not in ctest.kwargs["env"]

    @pytest.mark.parametrize(
        "args, diagnostic",
        [
            (["test", "-DBUILD_TESTING:BOOL=OFF"], "requires BUILD_TESTING=ON"),
            (["configure", "-DV5_HOST_TOOLCHAIN=other"], "V5_HOST_TOOLCHAIN is set by v5-cmake"),
            (["build", "-DCMAKE_TOOLCHAIN_FILE=other.cmake"], "CMAKE_TOOLCHAIN_FILE is set by v5-cmake"),
        ],
    )
    def test_rejects_conflicting_definitions_before_configuring(self, capsys, args, diagnostic):
        assert cli.main(args) != 0
        assert diagnostic in capsys.readouterr().err
        self.run_process.assert_not_called()


def test_install_share(tmp_path, monkeypatch, capsys):
    monkeypatch.chdir(tmp_path)
    monkeypatch.setenv("PREFIX", str(tmp_path / "prefix"))
    monkeypatch.setenv("PKG_NAME", "demo")
    source = tmp_path / "src/main.cpp"
    source.parent.mkdir()
    source.touch()

    assert cli.main(["install-share", "v5-sources", "src", "--destination", "nested/src"]) == 0
    assert (tmp_path / "prefix/share/v5-sources/demo/nested/src/main.cpp").is_file()
    assert cli.main(["install-share", "v5-sources", "src/main.cpp"]) == 0
    assert (tmp_path / "prefix/share/v5-sources/demo/main.cpp").is_file()

    outside = tmp_path / "outside"
    assert cli.main(["install-share", "v5-sources", "src", "--destination", str(outside)]) == 1
    assert "must be a relative path" in capsys.readouterr().err
    assert not outside.exists()
