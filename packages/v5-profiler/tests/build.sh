#!/usr/bin/env bash
set -eu
toolchain="$CONDA_PREFIX/share/v5-toolchain/v5-gcc.cmake"
for probe in baseline bezier timed opt-in; do
    dir="build/$probe"
    build() {
        cmake -S . -B "$dir" -G Ninja --toolchain "$toolchain" -Drz="${RAIDZEROLIB:-$PWD/../../../../RaidZeroLib}" -DPROBE="$probe" -DV5_PROFILE="$1"
        cmake --build "$dir" --target v5-bin-Sample
    }
    build OFF
done

# Use the same build tree to check incremental linking and restoration.
cp "$dir/programs/Sample.bin" "$dir/off.bin"
time build ON
cp "$dir/programs/Sample.bin" "$dir/on.bin"
cp "$dir/programs/Sample.elf" "$dir/on.elf"
time build ON
time build OFF
cmp "$dir/off.bin" "$dir/programs/Sample.bin"
