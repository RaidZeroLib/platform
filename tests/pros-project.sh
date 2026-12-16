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

assert all(package["name"] != "v5-gcc" for package in json.load(sys.stdin))
'

pixi run -e host test
pixi run -e host pixi v5 build robot
elf=build/pros/programs/robot.elf
bin=build/pros/programs/robot.bin
test -s "$elf"
test -s "$bin"
test -s build/compile_commands.json
rm "$bin"
pixi v5 build robot
test -s "$bin"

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
