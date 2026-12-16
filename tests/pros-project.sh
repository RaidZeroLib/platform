#!/usr/bin/env bash
# Run with pixi-v5 on PATH and an indexed Platform channel containing the rebuilt packages.
set -euo pipefail

channel=$(realpath "${1:?Pass the local Platform channel directory}")
scratch=$(mktemp -d)
trap 'rm -rf "$scratch"' EXIT

cd "$scratch"
pixi v5 new project robot --channel "file://$channel"
cd robot

for entry in host:v5-cmake pros:v5-cmake pros:rz-pros pros:v5-gcc \
    pros:v5-platform-mutex pros:v5-toolchain-mutex; do
    environment=${entry%%:*}
    package=${entry#*:}
    pixi list -e "$environment" --json "^$package$" | python3 -c '
import json
import sys
from pathlib import Path

packages = json.load(sys.stdin)
assert len(packages) == 1, packages
assert packages[0]["source"].rstrip("/") == Path(sys.argv[1]).as_uri(), packages
' "$channel"
done
pixi list -e host --json | python3 -c '
import json
import sys

assert all(not package["name"].startswith(("v5-gcc", "v5-toolchain-mutex", "v5-sysroot"))
           for package in json.load(sys.stdin))
'

test ! -e .pixi/envs/host/bin/arm-none-eabi-g++
pixi run -e host test
test ! -e .pixi/envs/host/bin/arm-none-eabi-g++

cat >> pixi.toml <<'EOF'
[tool.v5.program.practice]
environment = "pros"
target = "robot"
EOF
cat >> CMakeLists.txt <<'EOF'
if(V5_TOOLCHAIN AND DEFINED RZ_ORDER)
    if(NOT RZ_ORDER STREQUAL "second" OR NOT RZ_LABEL STREQUAL "Practice bot;heat=2"
            OR NOT RZ_EXTRA STREQUAL "a=b=c")
        message(FATAL_ERROR "The build definitions arrived out of order or were split.")
    endif()
endif()
EOF
pixi run -e host pixi v5 build practice -DRZ_ORDER=first '-DRZ_LABEL:STRING=Practice bot;heat=2' \
    -DRZ_EXTRA=a=b=c -DRZ_ORDER=second
grep -Fx 'RZ_ORDER:UNINITIALIZED=second' build/pros/CMakeCache.txt
grep -Fx 'RZ_LABEL:STRING=Practice bot;heat=2' build/pros/CMakeCache.txt
grep -Fx 'RZ_EXTRA:UNINITIALIZED=a=b=c' build/pros/CMakeCache.txt
elf=build/pros/programs/robot.elf
bin=build/pros/programs/robot.bin
test -s "$elf"
test -s "$bin"
test -s build/compile_commands.json
rm "$bin"
pixi v5 build robot
test -s "$bin"
grep -Fx 'RZ_LABEL:STRING=Practice bot;heat=2' build/pros/CMakeCache.txt

# A failed link or compilation must propagate even while an older pair is present.
cp src/main.cpp src/main.saved
printf '\n#error stale artifact regression\n' >> src/main.cpp
if pixi v5 build robot; then
    echo "Build accepted stale artifacts after compilation failed" >&2
    exit 1
fi
mv src/main.saved src/main.cpp

# Both artifacts are present, but CMake now knows robot only as a library.
sed -i 's/v5_program(robot SOURCES src PLATFORM v5::platform)/add_library(robot INTERFACE)/' CMakeLists.txt
if pixi v5 build robot; then
    echo "Build accepted stale artifacts after robot became a library" >&2
    exit 1
fi


# Removing the target altogether still leaves an older artifact pair on disk.
sed -i '/add_library(robot INTERFACE)/d' CMakeLists.txt
test -s "$elf"
test -s "$bin"
if pixi v5 build practice; then
    echo "Build accepted stale artifacts after robot was removed" >&2
    exit 1
fi

cd "$scratch"
pixi v5 new library Timer --platform pros --channel "file://$channel"
cd Timer
grep -F 'rz-pros ~=4.2.3' recipe/recipe.yaml
grep -F 'v5-gcc' recipe/recipe.yaml
pixi v5 build example
test -s build/pros/programs/example.elf
test -s build/pros/programs/example.bin

cd "$scratch"
pixi v5 new library Units --channel "file://$channel"
cd Units
test -s build/compile_commands.json
pixi run -e host test
