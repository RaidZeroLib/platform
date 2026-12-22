"""Exercise the packaged CMake API and driver with real host and V5 builds."""

import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory
import unittest


FIXTURES = Path(__file__).resolve().parent
PREFIX = Path(sys.prefix)
TOOLCHAIN = PREFIX / "share/v5-toolchain/toolchain.cmake"
DRIVER = ["v5-cmake"]


class IntegrationTests(unittest.TestCase):
    def setUp(self):
        self.work = Path(self.enterContext(TemporaryDirectory(prefix="v5-cmake-test-")))

    def command(self, *args, cwd=None, env=None, fails_with=None):
        result = subprocess.run(args, cwd=cwd or self.work, env=env, text=True, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT)
        details = f"{subprocess.list2cmdline(map(str, args))} exited {result.returncode}\n{result.stdout}"
        if fails_with is None:
            self.assertEqual(result.returncode, 0, details)
        else:
            self.assertNotEqual(result.returncode, 0, details)
            self.assertIn(fails_with, " ".join(result.stdout.split()), details)
        return result.stdout

    def configure(self, source, build, *options, cross=False, fails_with=None):
        toolchain = ("--toolchain", TOOLCHAIN) if cross else ()
        self.command("cmake", "-S", source, "-B", build, "-G", "Ninja",
                     f"-DCMAKE_PREFIX_PATH={PREFIX}", *toolchain, *options, fails_with=fails_with)

    def artifact(self, build, program):
        for suffix in ("elf", "bin"):
            self.assertGreater((build / "programs" / f"{program}.{suffix}").stat().st_size, 0)

    def test_cross_project_and_installed_consumer(self):
        author = self.work / "author"
        self.configure(FIXTURES / "project", author, "-DBUILD_TESTING=ON", cross=True)

        # Install before building. The component must carry sources and headers without an archive.
        component = self.work / "component"
        self.command("cmake", "--install", author, "--prefix", component, "--component", "greeter")
        self.assertTrue((component / "share/cmake/greeter/greeterConfig.cmake").is_file())
        self.assertTrue((component / "share/greeter/static/greeter/signature.txt").is_file())
        self.assertFalse((component / "share/punctuation").exists())
        self.assertFalse((component / "include/punctuation").exists())

        installed = self.work / "installed"
        self.command(*DRIVER, "install", "greeter", "sign", "punctuation", "--prefix", installed,
                     cwd=FIXTURES / "project")
        self.assertFalse((installed / "lib").exists())
        self.assertFalse((installed / "share/greeter/src/robot").exists())
        self.assertFalse((installed / "include/greeter/robot").exists())
        self.assertFalse((installed / "share/punctuation/src/main.cpp").exists())
        self.assertEqual((installed / "share/greeter/src/shared/identity.cpp").read_bytes(),
                         (installed / "share/sign/src/shared/identity.cpp").read_bytes())

        self.command("cmake", "--build", author)
        self.artifact(author, "robot")
        self.assertIn("include/c++", (author / "compile_commands.json").read_text())

        shutil.copytree(FIXTURES / "platform/share", installed / "share", dirs_exist_ok=True)
        self.command(*DRIVER, "check-library", "sign", "punctuation", "--prefix", installed)
        consumer = self.work / "consumer"
        search = f"-DCMAKE_PREFIX_PATH={installed};{PREFIX}"
        self.configure(FIXTURES / "consumer", consumer, search, cross=True)
        self.command("cmake", "--build", consumer)
        self.artifact(consumer, "consumer")
        self.configure(FIXTURES / "consumer", consumer, search, "-DCLAIM_GREETER=ON", cross=True,
                       fails_with="find_package(greeter) found the library greeter, but this project already has a target named greeter")

        # CTest is allowed in a cross project. Its host-only helper is not.
        self.configure(FIXTURES / "project", author, "-DADD_HOST_TEST=ON", cross=True,
                       fails_with="v5_test(host-only) is a test that runs on this computer, but this build uses the V5 toolchain")

    def test_local_library_and_artifact_rebuilds(self):
        source = self.work / "local"
        build = source / "build/pros"
        shutil.copytree(FIXTURES / "local", source)
        manifest = source / "pixi.toml"
        manifest.touch()
        env = dict(os.environ, PIXI_PROJECT_MANIFEST=str(manifest),
                   PIXI_ENVIRONMENT_NAME="pros")
        selected = (*DRIVER, "build", "second")
        self.configure(source, build, cross=True)
        self.command("cmake", "--build", build, "--target", "first")
        self.artifact(build, "first")
        second = build / "programs/second.bin"
        self.assertFalse(second.exists())
        self.command("cmake", "--build", build)
        self.artifact(build, "second")
        second.unlink()
        self.command(*selected, env=env)
        self.artifact(build, "second")
        first = build / "programs/first.bin"
        before = first.read_bytes()
        (source / "asset.txt").write_text("Updated local asset bytes\n")
        self.command("cmake", "--build", build)
        self.assertNotEqual(before, first.read_bytes())
        stage = self.work / "stage"
        self.command("cmake", "--install", build, "--prefix", stage)
        self.assertFalse(stage.exists())

        # A successful ordinary target build must not make the old image uploadable.
        declarations = source / "programs/CMakeLists.txt"
        for replacement in ("add_library(second INTERFACE)", ""):
            declarations.write_text(replacement)
            self.command(*selected, env=env, fails_with="v5-bin-second")
            self.assertTrue(second.exists())

    def test_host_driver_lto_and_independent_library_check(self):
        source = self.work / "host project"
        shutil.copytree(FIXTURES / "host", source)
        manifest = source / "pixi.toml"
        manifest.touch()
        env = dict(os.environ, PIXI_PROJECT_MANIFEST=str(manifest),
                   PIXI_ENVIRONMENT_NAME="host", CMAKE_TOOLCHAIN_FILE=str(source / "foreign-toolchain.cmake"))
        build = source / "build/host"
        self.command(*DRIVER, "configure", "-DCMAKE_CXX_FLAGS=-flto -flto-partition=max",
                     "-DNAME=first", "-DNAME:STRING=second; x=y", cwd=source, env=env)
        cache = build / "CMakeCache.txt"
        self.assertIn("BUILD_TESTING:BOOL=OFF", cache.read_text())
        self.assertFalse((build / "CTestTestfile.cmake").exists())
        self.command(*DRIVER, "test", cwd=source, env=env)
        self.command(*DRIVER, "configure", cwd=source, env=env)
        self.assertIn("BUILD_TESTING:BOOL=ON", cache.read_text())
        self.assertIn("NAME:STRING=second; x=y", cache.read_text())
        commands = json.loads((build / "compile_commands.json").read_text())
        assets = next(entry["command"] for entry in commands if entry["file"].endswith("counter-assets.cpp"))
        self.assertIn("-fno-lto", assets)
        self.command(*DRIVER, "test", "-R", "^missing-test$", cwd=source, env=env, fails_with="No tests were found")

        installed = self.work / "host install"
        self.command(*DRIVER, "install", "counter", cwd=source, env=dict(env, PREFIX=str(installed)))
        self.assertTrue((installed / "include/public/value.hpp").is_file())
        # Other packages can install files in the same directory.
        (installed / "include/counter/unrelated.hpp").write_text('#error "not part of counter"')
        config = installed / "share/cmake/counter/counterConfig.cmake"
        with config.open("a") as file:
            file.write("""
if(NOT V5_TOOLCHAIN AND DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    message(FATAL_ERROR "The host consumer inherited CMAKE_TOOLCHAIN_FILE")
endif()
""")
        check = (*DRIVER, "check-library", "--prefix", installed, "counter")
        self.command(*check, env=env)
        self.command(*DRIVER, "check-library", "--prefix", installed, "missing",
                     fails_with="missingConfig.cmake")
        ordinary = installed / "share/cmake/ordinary/ordinaryConfig.cmake"
        ordinary.parent.mkdir(parents=True)
        ordinary.write_text("add_library(ordinary INTERFACE IMPORTED)")
        self.command(*DRIVER, "install", "ordinary", "--prefix", installed, cwd=source,
                     fails_with="did not install")
        self.command(*DRIVER, "check-library", "--prefix", installed, "ordinary",
                     fails_with="does not provide a v5_library target")

    def test_installed_consumer_reports_missing_requirements(self):
        build = self.work / "leaky"
        installed = self.work / "installed"
        self.configure(FIXTURES / "leaky", build, cross=True)
        self.command("cmake", "--build", build, "--target", "unbuilt", "definitions")
        self.command("cmake", "--install", build, "--prefix", installed)
        for library, diagnostic in (
            ("leaky", "links dependency, which isn't a target"),
            ("unbuilt", "secret.hpp: No such file"),
            ("definitions", "error: #error AUTHOR_DEFINITION is required"),
            ("understated", "'expected' in namespace 'std' does not name a template type"),
        ):
            with self.subTest(library=library):
                self.command(*DRIVER, "check-library", "--prefix", installed,
                             library, fails_with=diagnostic)

    def test_third_party_platform(self):
        prefix = self.work / "third party prefix"
        generic = prefix / "share/v5-platform"
        generic.mkdir(parents=True)
        template = (PREFIX / "share/v5-cmake/templates/v5-platform-config.cmake.in").read_text()
        config = template.replace("@PLATFORM@", "stand-in").replace("@PLATFORM_PACKAGE@", "demo-runtime")
        (generic / "v5-platform-config.cmake").write_text(config.replace("@PLATFORM_TARGET@", "demo::kernel"))
        provider = prefix / "share/demo-runtime"
        provider.mkdir()
        (provider / "demo-runtime-config.cmake").write_text(
            "find_package(v5-cmake REQUIRED)\nadd_library(demo::kernel INTERFACE IMPORTED)\nv5_platform(demo::kernel)\n"
        )
        build = self.work / "platform"
        search = f"-DCMAKE_PREFIX_PATH={prefix};{PREFIX}"
        self.configure(FIXTURES / "platform-config", build, search)
        shutil.rmtree(provider)
        self.configure(FIXTURES / "platform-config", build, search, "-Udemo-runtime_DIR",
                       fails_with='provided by "demo-runtime"')

    def test_argument_errors(self):
        # These fail before CMake needs a compiler or generates a build graph.
        for case, diagnostic in (
            ("bare-sources", "was given src: name sources with SOURCES"),
            ("empty-keyword", "has SOURCES with nothing after it"),
            ("missing-source", "has SOURCES src/typo, which doesn't exist"),
            ("missing-bare-library", "links missing_library, which isn't a target"),
            ("header-only-asset", "has ASSETS but no SOURCES"),
        ):
            with self.subTest(case=case):
                self.configure(FIXTURES / "mistakes", self.work / case, f"-DMISTAKE={case}",
                               cross=True, fails_with=diagnostic)

    def test_distribution_and_platform_errors(self):
        for case, diagnostic in (
            ("added-source", "extra.cpp, which doesn't ship with it"),
            ("asset-outside", "has ASSETS ../platform, which is outside the project"),
            ("asset-same-name", "assets static/data.txt and static/mistake/data.txt, both named data.txt"),
            ("headers-escape", "has HEADERS include/../../platform, which is outside the project"),
            ("package-file-collision", "to share/mistake/CMakeLists.txt, already claimed by mistake"),
            ("project-target", "links helper, which a team's project won't have"),
            ("private-platform", "pass it as v5_library(mistake PLATFORM test::platform)"),
            ("shared-file", "to include/mistake/mistake.hpp, already claimed by mistake"),
            ("two-libraries", "give second its own file"),
        ):
            with self.subTest(case=case):
                self.configure(FIXTURES / "mistakes", self.work / case, f"-DMISTAKE={case}", cross=True,
                               fails_with=diagnostic)
