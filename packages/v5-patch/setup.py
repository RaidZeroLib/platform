import os

import pybind11
from setuptools import Extension, setup

setup(
    version=os.environ["PKG_VERSION"],
    options={"build_ext": {"compiler": "mingw32"}} if os.name == "nt" else {},
    ext_modules=[
        Extension("v5_patch.core", ["vendor/bsdiff4/core.c"]),
        Extension(
            "v5_patch.encode",
            ["src/v5_patch/encode.cpp"],
            include_dirs=["shared", pybind11.get_include()],
            extra_compile_args=["-std=c++17", "-fvisibility=hidden"],
            extra_link_args=["-static"] if os.name == "nt" else [],
        ),
    ],
)
