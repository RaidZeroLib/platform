# platform

Toolchain and tools for building VEX V5 programs with [Pixi](https://pixi.sh).

| Package      | Contents                                                              |
| ------------ | --------------------------------------------------------------------- |
| [`pixi-v5`](packages/pixi-v5/README.md) | CLI for creating, building, uploading and debugging V5 programs |
| `v5-sysroot` | newlib, libstdc++, libgcc and crt files for the V5 (Cortex-A9, Thumb, hard float) |
| `v5-gcc`     | GCC for V5 (`arm-none-eabi-*`)                                        |
| `v5-host-gcc` | GCC for native builds and tests on your computer |
| `v5-gtest` | GoogleTest for the host |
| `v5-sdk`     | VEXos's functions as C and C++ headers, or (`mock_*` builds) mocked for tests |
| `v5-cmake`   | CMake functions and a build driver for V5 programs, source libraries, and host tests |
| `v5-patch`   | Host encoder and prebuilt ARM bootstrap for differential uploads |
| `v5-templates` | Shared project and library templates and their Python renderer |
| [`v5-guides`](packages/v5-guides/guides/README.md) | Guides for developing V5 programs with Pixi |
| [`v5-skills`](packages/v5-skills/skills/README.md) | AI skills for developing V5 programs with Pixi |

## Development

| Command | What it does |
| ------- | ------------ |
| `pixi run test <package>` | Build and test one package against published dependencies |
| `pixi run integration` | Rebuild and test all packages together then run integration tests |
| `pixi run build` | Rebuild and test all packages together |
| `pixi run v5` | Run the local cli |
| `pixi run format` | Format |
| `pixi run lint` | Lint |
| `pixi run clean` | Remove builds including cached downloads |
