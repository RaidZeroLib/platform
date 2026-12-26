import os

from pybind11.setup_helpers import Pybind11Extension
from setuptools import Extension, setup

setup(
    version=os.environ["PKG_VERSION"],
    ext_modules=[
        Extension("v5_patch.core", ["vendor/bsdiff4/core.c"]),
        Pybind11Extension("v5_patch.encode", ["src/v5_patch/encode.cpp"], include_dirs=["shared"], cxx_std=17),
    ],
)
