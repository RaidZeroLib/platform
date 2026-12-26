"""Copy pybind11's license next to the source, since its code is compiled into the encoder."""

import shutil
from importlib.metadata import files

license_file = next(
    path for path in files("pybind11")
    if path.parts[-2:] == ("licenses", "LICENSE")
)
shutil.copyfile(license_file.locate(), "pybind11-LICENSE")
