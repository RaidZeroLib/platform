import subprocess

import pytest


@pytest.fixture
def command(tmp_path):
    def run(*args, cwd=None, env=None, fails_with=None):
        result = subprocess.run(args, cwd=cwd or tmp_path, env=env, text=True, stdout=subprocess.PIPE,
                                stderr=subprocess.STDOUT)
        details = f"{subprocess.list2cmdline(map(str, args))} exited {result.returncode}\n{result.stdout}"
        if fails_with is None:
            assert result.returncode == 0, details
        else:
            assert result.returncode != 0, details
            assert fails_with in " ".join(result.stdout.split()), details

    return run
