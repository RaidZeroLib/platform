# platform

Toolchain and tools for building VEX V5 programs with [Pixi](https://pixi.sh).

| Package      | Contents                                                              |
| ------------ | --------------------------------------------------------------------- |
| [`pixi-v5`](packages/pixi-v5/README.md) | CLI for creating, building, uploading and debugging V5 programs |
| `v5-sysroot` | newlib, libstdc++, libgcc and crt files for the V5 (Cortex-A9, Thumb, hard float) |
| `v5-gcc`     | GCC for V5 (`arm-none-eabi-*`)                                        |
| `v5-sdk`     | VEXos's functions as C and C++ headers, or (`mock_*` builds) mocked for tests |
| `v5-cmake`   | CMake functions and a build driver for V5 programs, source libraries, and host tests |
| `v5-patch`   | Host encoder and prebuilt ARM bootstrap for differential uploads |
| `v5-templates` | Shared project and portable library templates |
| [`v5-guides`](packages/v5-guides/guides/README.md) | Guides for developing V5 programs with Pixi |
| [`v5-skills`](packages/v5-skills/skills/README.md) | AI skills for developing V5 programs with Pixi |

## Development

Run the CLI from the working tree with `pixi run v5`.

Run `pixi run test` for all unit tests or `pixi run integration` to build and test the installed packages.
To focus on one package, pass filters directly to pytest or CTest.

```sh
pixi run pytest packages/v5-patch
pixi run ctest -R '^v5-sdk\.'
```

Keep unit tests with their package, using pytest for Python and GoogleTest for C++.
CMake discovers host tests in `packages/*/tests/CMakeLists.txt`.
Keep standalone CMake projects in subdirectories such as `tests/toolchain/`.
Prefix CTest names with the package name, such as `v5-sdk.`.
Put integration tests in [tests/](tests/) under `host/`, `v5/`, `cli/` or `packaging/`.

## Building

Build and test all packages or one package and its local dependencies.

```sh
pixi run build
pixi run build pixi-v5
```

Local edits trigger incremental rebuilds without a version bump.
Run `pixi run clean` to clear local builds and downloads.

Packages land in `output/`, which works as a local channel.

```toml
channels = ["file:///path/to/platform/output", "conda-forge"]
```

## Formatting and linting

```sh
pixi run format
pixi run lint
```
