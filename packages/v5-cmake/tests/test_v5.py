import os
from pathlib import Path
import shutil
import sys

import pytest


FIXTURES = Path(__file__).resolve().parent
PREFIX = Path(sys.prefix)
TOOLCHAIN = PREFIX / "share/v5-toolchain/toolchain.cmake"


@pytest.fixture
def configure(command):
    def run(source, build, *options, cross=False, fails_with=None):
        toolchain = ("--toolchain", TOOLCHAIN) if cross else ()
        command("cmake", "-S", source, "-B", build, "-G", "Ninja",
                f"-DCMAKE_PREFIX_PATH={PREFIX}", *toolchain, *options, fails_with=fails_with)

    return run


def assert_artifacts(build, program):
    for suffix in ("elf", "bin"):
        assert (build / "programs" / f"{program}.{suffix}").stat().st_size > 0


def test_cross_project_and_installed_consumer(tmp_path, command, configure):
    author = tmp_path / "author"
    configure(FIXTURES / "project", author, "-DBUILD_TESTING=ON", cross=True)

    # Install before building. The component must carry sources and headers without an archive.
    component = tmp_path / "component"
    command("cmake", "--install", author, "--prefix", component, "--component", "greeter")
    assert (component / "share/cmake/greeter/greeterConfig.cmake").is_file()
    assert (component / "share/greeter/static/greeter/signature.txt").is_file()
    assert not (component / "share/punctuation").exists()
    assert not (component / "include/punctuation").exists()

    installed = tmp_path / "installed"
    command("v5-cmake", "install", "greeter", "sign", "punctuation", "--prefix", installed,
            cwd=FIXTURES / "project")
    assert not (installed / "lib").exists()
    assert not (installed / "share/greeter/src/robot").exists()
    assert not (installed / "include/greeter/robot").exists()
    assert not (installed / "share/punctuation/src/main.cpp").exists()
    greeter = installed / "share/greeter/src/shared/identity.cpp"
    sign = installed / "share/sign/src/shared/identity.cpp"
    assert greeter.read_bytes() == sign.read_bytes()

    command("cmake", "--build", author)
    assert_artifacts(author, "robot")
    assert "include/c++" in (author / "compile_commands.json").read_text()

    shutil.copytree(FIXTURES / "platform/share", installed / "share", dirs_exist_ok=True)
    command("v5-cmake", "check-library", "sign", "punctuation", "--prefix", installed)
    consumer = tmp_path / "consumer"
    search = f"-DCMAKE_PREFIX_PATH={installed};{PREFIX}"
    configure(FIXTURES / "consumer", consumer, search, cross=True)
    command("cmake", "--build", consumer)
    assert_artifacts(consumer, "consumer")
    configure(FIXTURES / "consumer", consumer, search, "-DCLAIM_GREETER=ON", cross=True,
              fails_with="find_package(greeter) found the library greeter, but this project already has a target named greeter")

    # CTest is allowed in a cross project. Its host-only helper is not.
    configure(FIXTURES / "project", author, "-DADD_HOST_TEST=ON", cross=True,
              fails_with="v5_test(host-only) is a test that runs on this computer, but this build uses the V5 toolchain")


def test_local_library_and_artifact_rebuilds(tmp_path, command, configure):
    source = tmp_path / "local"
    build = source / "build/pros"
    shutil.copytree(FIXTURES / "local", source)
    manifest = source / "pixi.toml"
    manifest.touch()
    env = dict(os.environ, PIXI_PROJECT_MANIFEST=str(manifest),
               PIXI_ENVIRONMENT_NAME="pros")
    selected = ("v5-cmake", "build", "second")
    configure(source, build, cross=True)
    command("cmake", "--build", build, "--target", "first")
    assert_artifacts(build, "first")
    second = build / "programs/second.bin"
    assert not second.exists()
    command("cmake", "--build", build)
    assert_artifacts(build, "second")
    second.unlink()
    command(*selected, env=env)
    assert_artifacts(build, "second")
    first = build / "programs/first.bin"
    before = first.read_bytes()
    (source / "asset.txt").write_text("Updated local asset bytes\n")
    command("cmake", "--build", build)
    assert before != first.read_bytes()
    stage = tmp_path / "stage"
    command("cmake", "--install", build, "--prefix", stage)
    assert not stage.exists()

    # A successful ordinary target build must not make the old image uploadable.
    declarations = source / "programs/CMakeLists.txt"
    for replacement in ("add_library(second INTERFACE)", ""):
        declarations.write_text(replacement)
        command(*selected, env=env, fails_with="v5-bin-second")
        assert second.exists()


def test_installed_consumer_reports_missing_requirements(tmp_path, command, configure):
    build = tmp_path / "leaky"
    installed = tmp_path / "installed"
    configure(FIXTURES / "leaky", build, cross=True)
    command("cmake", "--build", build, "--target", "unbuilt", "definitions")
    command("cmake", "--install", build, "--prefix", installed)
    for library, diagnostic in (
        ("leaky", "links dependency, which isn't a target"),
        ("unbuilt", "secret.hpp: No such file"),
        ("definitions", "error: #error AUTHOR_DEFINITION is required"),
        ("understated", "'expected' in namespace 'std' does not name a template type"),
    ):
        command("v5-cmake", "check-library", library, "--prefix", installed, fails_with=diagnostic)


def test_third_party_platform(tmp_path, configure):
    prefix = tmp_path / "third party prefix"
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
    build = tmp_path / "platform"
    search = f"-DCMAKE_PREFIX_PATH={prefix};{PREFIX}"
    configure(FIXTURES / "platform-config", build, search)
    shutil.rmtree(provider)
    configure(FIXTURES / "platform-config", build, search, "-Udemo-runtime_DIR",
              fails_with='provided by "demo-runtime"')


@pytest.mark.parametrize("case, diagnostic", [
    ("bare-sources", "was given src: name sources with SOURCES"),
    ("empty-keyword", "has SOURCES with nothing after it"),
    ("missing-source", "has SOURCES src/typo, which doesn't exist"),
    ("missing-bare-library", "links missing_library, which isn't a target"),
    ("header-only-asset", "has ASSETS but no SOURCES"),
    ("added-source", "extra.cpp, which doesn't ship with it"),
    ("asset-outside", "has ASSETS ../platform, which is outside the project"),
    ("asset-same-name", "assets static/data.txt and static/mistake/data.txt, both named data.txt"),
    ("headers-escape", "has HEADERS include/../../platform, which is outside the project"),
    ("package-file-collision", "to share/mistake/CMakeLists.txt, already claimed by mistake"),
    ("project-target", "links helper, which a team's project won't have"),
    ("private-platform", "pass it as v5_library(mistake PLATFORM test::platform)"),
    ("shared-file", "to include/mistake/mistake.hpp, already claimed by mistake"),
    ("two-libraries", "give second its own file"),
])
def test_configuration_errors(tmp_path, configure, case, diagnostic):
    configure(FIXTURES / "mistakes", tmp_path / case, f"-DMISTAKE={case}", cross=True, fails_with=diagnostic)
