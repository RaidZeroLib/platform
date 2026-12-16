"""Fast tests of the Python driver, without invoking a compiler."""

from contextlib import redirect_stderr
import io
import json
import os
from pathlib import Path
import sys
from tempfile import TemporaryDirectory
import unittest
from unittest.mock import patch

from v5_cmake import build, clangd, cli


class CompilationDatabaseTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(TemporaryDirectory(prefix="v5 project ")))
        self.build = self.root / "build"
        self.compiler = self.root / "a compiler"
        self.compiler.touch()
        self.source = self.root / "drive.cpp"
        self.source.touch()
        self.toolchain = self.root / "toolchain.cmake"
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
        host = {"directory": str(self.root), "file": "./drive.cpp",
                "arguments": [str(self.compiler), "-DHOST"]}
        cross = dict(host, file=str(self.source), arguments=[str(self.compiler), "-DA"])
        later = dict(cross, arguments=[str(self.compiler), "-DZ"])
        self.database("a-host", [host])
        self.database("z-cross", [later], self.toolchain)
        self.database("b-cross", [later, cross], self.toolchain)
        self.assertEqual(self.merged(), [cross])
        self.assertEqual(self.merged(), [cross])

    def test_relative_sources_and_compiler_paths(self):
        entry = {"directory": str(self.root), "file": "./drive.cpp",
                 "command": f'"./{self.compiler.name}" -c "./drive.cpp"'}
        self.database("host", [entry])
        self.assertEqual(self.merged(), [entry])

    def test_ignores_stale_and_invalid_databases(self):
        valid = {"directory": str(self.root), "file": str(self.source),
                 "arguments": [str(self.compiler), "-DVALID"]}
        self.database("z-valid", [valid, dict(valid, file="deleted.cpp"),
                                  dict(valid, arguments=[str(self.root / "deleted-compiler")])])
        self.database("a-missing-toolchain", [dict(valid, arguments=[str(self.compiler), "-DSTALE"])],
                      self.root / "deleted-toolchain.cmake")
        self.database("b-other-project", [dict(valid, arguments=[str(self.compiler), "-DOTHER"])],
                      project=self.root / "old-checkout")
        broken = self.database("c-invalid-json", [])
        (broken / "compile_commands.json").write_text("{")
        self.assertEqual(self.merged(), [valid])


class DriverArgumentsTests(unittest.TestCase):
    def setUp(self):
        self.root = Path(self.enterContext(TemporaryDirectory(prefix="v5 project ")))
        prefix = self.root / "pixi prefix"
        self.toolchain = prefix / "share/v5-toolchain/toolchain.cmake"
        self.toolchain.parent.mkdir(parents=True)
        self.toolchain.touch()
        self.enterContext(patch.dict(os.environ, {
            "CONDA_PREFIX": str(prefix),
            "PIXI_PROJECT_MANIFEST": str(self.root / "pixi.toml"),
            "PIXI_ENVIRONMENT_NAME": "demo",
            "CMAKE_TOOLCHAIN_FILE": "unrelated.cmake",
        }))
        self.enterContext(patch.object(build, "find_tool", side_effect=lambda prefix, name: name))
        self.enterContext(patch.object(build, "merge_compile_commands"))
        self.run_process = self.enterContext(patch.object(build.subprocess, "run"))

    def invoke(self, *args):
        with patch.object(sys, "argv", ["v5-cmake", *args]):
            return cli.main()

    def test_build_forwards_definitions_intact_and_in_order(self):
        flags = ["-DNAME=first", "-DNAME:STRING=second; x=y", "-DLOG=ON"]
        self.assertEqual(self.invoke("build", "--target", "v5-bin-robot", *flags), 0)
        configure, compile = self.run_process.call_args_list
        self.assertEqual(configure.args[0][-len(flags):], flags)
        self.assertIn(str(self.toolchain), configure.args[0])
        self.assertEqual(compile.args[0], ["cmake", "--build", str(self.root / "build/demo"), "--target", "v5-bin-robot"])
        for call in (configure, compile):
            self.assertNotIn("CMAKE_TOOLCHAIN_FILE", call.kwargs["env"])

    def test_test_forwards_filters_to_ctest_only(self):
        self.assertEqual(self.invoke("test", "-R", "counter|drive", "-L", "host tests"), 0)
        configure, compile, ctest = self.run_process.call_args_list
        self.assertIn("-DBUILD_TESTING:BOOL=ON", configure.args[0])
        self.assertNotIn("--toolchain", configure.args[0])
        self.assertNotIn("-R", configure.args[0])
        self.assertNotIn("-L", compile.args[0])
        self.assertEqual(ctest.args[0][-4:], ["-R", "counter|drive", "-L", "host tests"])
        self.assertIn("--no-tests=error", ctest.args[0])
        self.assertNotIn("CMAKE_TOOLCHAIN_FILE", ctest.kwargs["env"])

    def test_rejects_conflicting_definitions_before_configuring(self):
        for args, diagnostic in (
            (["test", "-DBUILD_TESTING:BOOL=OFF"], "requires BUILD_TESTING=ON"),
            (["build", "-DCMAKE_TOOLCHAIN_FILE=other.cmake"], "CMAKE_TOOLCHAIN_FILE is set by v5-cmake"),
        ):
            with self.subTest(args=args), redirect_stderr(io.StringIO()) as output:
                self.assertNotEqual(self.invoke(*args), 0)
                self.assertIn(diagnostic, output.getvalue())
        self.run_process.assert_not_called()
