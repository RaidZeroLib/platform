# platform

Toolchain, runtime and tools for building VEX V5 programs with [pixi](https://pixi.sh).

| Package      | Contents                                                              |
| ------------ | --------------------------------------------------------------------- |
| `v5-sysroot` | newlib, libstdc++, libgcc and crt files for the V5 (Cortex-A9, Thumb, hard float) |
| `v5-gcc`     | GCC for V5 (`arm-none-eabi-*`)                                        |
| `v5-sdk`     | VEXos's functions as C and C++ headers, or (`mock_*` builds) mocked for tests |
| `v5-cmake`   | CMake functions and a build driver for V5 programs, source libraries, and host tests |
| `v5-templates` | Shared project and portable library templates |
| `rz-pros`    | The PROS 4 kernel as a platform for `v5-cmake`                        |

## Building

```sh
pixi run build
```

Packages land in `output/`, which works as a local channel:

```toml
channels = ["file:///path/to/platform/output", "conda-forge"]
```

## Building with v5-cmake

A V5 toolchain file sets the CMake variable `V5_TOOLCHAIN` to its Pixi package name, such as `v5-gcc`.
Use `if(V5_TOOLCHAIN)` for any V5 build and `CMAKE_CXX_COMPILER_ID` for compiler-specific flags.
Generated library recipes read the environment variable `V5_TOOLCHAIN` when selecting a verification
package (default `v5-gcc`). The loaded toolchain file determines the CMake value independently.

Run `v5-cmake build` in a Pixi environment with a V5 toolchain. Use `--target` to select a CMake target.
`v5-cmake configure --mode v5|host` configures the environment's build directory and updates the editor
database. `v5-cmake test` enables host tests, builds, and runs CTest.

All three commands accept repeatable `-DKEY[:TYPE]=VALUE` definitions in order. CMake caches these settings for
later builds in the same environment. Configure and build respect the project's `BUILD_TESTING` default.
The templates default it to OFF. The test command sets it to ON.

`v5_library(name LOCAL ...)` creates a library for targets in the same project. Use
`v5-cmake check-library name` to build an installed library in a fresh native consumer. Pass
`--toolchain FILE` to use a CMake toolchain file instead. Each invocation checks one toolchain.
Use `--prefix /path/to/install` to select another library installation. Specify one or more
source library names to check.

```sh
v5-cmake check-library Timer --toolchain "$CONDA_PREFIX/share/v5-toolchain/toolchain.cmake"
```

## Licenses

The files in this repository are MIT licensed. Each package includes its upstream license text, and the toolchain
packages link to their source.

`rz-pros` does not redistribute PROS: each machine downloads the kernel and LVGL from PROS's releases. It is
not affiliated with or supported by PROS.
