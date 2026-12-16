# platform

Toolchain, runtime and tools for building VEX V5 programs with [pixi](https://pixi.sh).

| Package      | Contents                                                              |
| ------------ | --------------------------------------------------------------------- |
| `v5-sysroot` | newlib, libstdc++, libgcc and crt files for the V5 (Cortex-A9, Thumb, hard float) |
| `v5-gcc`     | GCC for V5 (`arm-none-eabi-*`)                                        |
| `v5-sdk`     | VEXos's functions as C and C++ headers, or (`mock_*` builds) mocked for tests |
| `v5-cmake`   | CMake functions for V5 programs and source libraries, and the library check |
| `rz-pros`    | The PROS 4 kernel as a platform for `v5-cmake`                        |

## Selecting a V5 toolchain

`v5-gcc` installs its CMake toolchain at `share/v5-toolchain/toolchain.cmake` in the active prefix. The
`share/v5-gcc/toolchain.cmake` path remains available for existing projects and recipes.

The GCC package requires the `gcc_0` build of `v5-toolchain-mutex` 1.0. Another active compiler can require its own
build of that mutex. For projects adopting the shared path, require GCC build 3 or newer so the solver cannot select
a published GCC build that predates the mutex:

```toml
v5-gcc = { version = "*", build-number = ">=3" }
```

## Building

```sh
pixi run build
```

Packages land in `output/`, which works as a local channel:

```toml
channels = ["file:///path/to/platform/output", "conda-forge"]
```

## Licenses

The files in this repository are MIT licensed. Each package includes its upstream license text, and the toolchain
packages link to their source.

`rz-pros` does not redistribute PROS: each machine downloads the kernel and LVGL from PROS's releases. It is
not affiliated with or supported by PROS.
