from pathlib import Path


def test_sdk_headers_and_linking(tmp_path, command, configure):
    build = tmp_path / "sdk"
    configure(Path(__file__).resolve().parent / "sdk", build)
    command("cmake", "--build", build)
