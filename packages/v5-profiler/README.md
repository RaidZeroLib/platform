# V5 profiler prototype

This source package samples the program counter and task ID at each 1 ms PROS tick.
It records 10,000 samples starting at user initialization and then sends the buffer over USB.
The tick handler reads the PROS 4.2.3 IRQ stack and task layout directly.
Check those offsets before trying another kernel.

## Opt in

Install the local package in a PROS environment and link the executable.

```cmake
find_package(v5-profiler CONFIG REQUIRED)
target_link_libraries(robot PRIVATE v5::profiler)
```

The CMake target adds `src/pros.cpp` and wraps `FreeRTOS_Tick_Handler` and `user_initialize` at link time.
The sampler has no dependency on RaidZeroLib, Python or Rust.
A conventional PROS build would need the same source and linker flags plus a serial adapter.
Stock PROS enables COBS by default, while this experiment assumes raw serial from the Platform PROS package.
Only use it with a test program.
Binary packets share stdout with application logs and can be lost.

## Reproduce the experiments

From `tests/`, run `bash build.sh` in an activated V5 environment with PROS 4.2.3, v5-gcc, v5-cmake and Ninja.
For the path benchmarks, set `RAIDZEROLIB` to a RaidZeroLib checkout with its PROS environment installed for Au headers.
The default is a sibling checkout named RaidZeroLib.

| Probe | Purpose |
|---|---|
| baseline | Compare two CPU loops separated by a sleep. |
| bezier | Alternate capture on and off while discretizing a cubic Bézier curve. |
| opt-in | Compare an ordinary executable with a link-time initialization probe and check binary restoration. |
| timed | Exercise the packaged sampler across tasks while printing log lines. |

With Unicorn 2 and Arm binutils, run the baseline checks without a Brain.

```sh
python check_irq.py
python ../tools/report.py build/baseline/programs/Sample.elf < build/baseline/simulated.txt
```

For wired tests, use Python with pixi-v5 and pyserial installed and the pixi-v5 executable on PATH.
Choose an empty slot or a slot containing a previous `PC probe`.
The script uploads once, restarts the program for subsequent runs and stops it after each capture.
It leaves the probe installed.

```sh
python capture.py timed --slot 7 --repeat 3
python ../tools/timed.py build/timed/programs/Sample.0.raw --elf build/timed/programs/Sample.elf
```

Add `--task ID` to the decoder to filter samples.
Keep the corresponding ELF with each capture before rebuilding.
The decoder rejects missing or corrupt samples.
It cannot recover lost data or identify a mismatched ELF.
For the opt-in comparison run `capture.py opt-in` with and without `--profile` and supply the same slot.

## Chronon experiment

Run these commands in `tools/chronon/` with Cargo and Chronon 0.18.0.

```sh
cargo run --locked < bezier.tsv
chronon-query top brain.bin --sort self-time
chronon replay brain.bin -f speedscope -o brain.speedscope.json
```

The fixture contains file, function, line and hit count for 750 measured samples.
The converter synthesizes a timeline from the histogram to test counts and exports.
Only the timed probe preserves sample order and task identity.
