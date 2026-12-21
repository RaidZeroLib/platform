# platform

Toolchain, runtime and tools for building VEX V5 programs with [pixi](https://pixi.sh).

| Package      | Contents                                                              |
| ------------ | --------------------------------------------------------------------- |
| `v5-sysroot` | newlib, libstdc++, libgcc and crt files for the V5 (Cortex-A9, Thumb, hard float) |
| `v5-gcc`     | GCC for V5 (`arm-none-eabi-*`)                                        |
| `v5-sdk`     | VEXos's functions as C and C++ headers, or (`mock_*` builds) mocked for tests |
| `v5-cmake`   | CMake functions and a build driver for V5 programs, source libraries, and host tests |
| `v5-patch`   | Host encoder and prebuilt ARM bootstrap for differential uploads |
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

## Licenses

The files in this repository are MIT licensed. Each package includes its upstream license text, and the toolchain
packages link to their source.

`rz-pros` does not redistribute PROS: each machine downloads the kernel and LVGL from PROS's releases. It is
not affiliated with or supported by PROS.
