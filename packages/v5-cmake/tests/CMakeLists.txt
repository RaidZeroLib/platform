# v5-cmake's tests, which its recipe runs with v5-cmake installed. Each test is a shell script, which stops at the first
# command that fails. It runs in the build folder, with $TESTS for this folder, $TOOLCHAIN for the V5 toolchain file,
# and v5-cmake on PATH. Each mistakes/cases/<mistake>.cmake is a test too, which its comment describes.
# Configure again after changing a comment: the build folder reads them then.
cmake_minimum_required(VERSION 4.0)
project(v5-cmake-tests NONE)
enable_testing()

set(share "$ENV{CONDA_PREFIX}/share/v5-cmake")
set(environment "TESTS=${CMAKE_CURRENT_SOURCE_DIR}" "TOOLCHAIN=$ENV{CONDA_PREFIX}/share/v5-toolchain/toolchain.cmake")

# check(<name> [NEEDS <test>...] [STOPS <message>] SCRIPT <script>)
#
#   NEEDS   The tests whose output it uses, which run first. If one fails, this one doesn't run.
#   STOPS   A message it passes only by printing, as a configure or build that fails with it does. The message may wrap
#           where it has spaces.
#   SCRIPT  The script it runs.
function(check name)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "STOPS;SCRIPT" "NEEDS")
    # A file keeps the script as it is: CMake would split a command at its semicolons
    string(REPLACE "/" "-" file "${name}")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/scripts/${file}.sh" "${arg_SCRIPT}")
    add_test(NAME ${name} COMMAND sh -xe "scripts/${file}.sh" WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
    set_tests_properties(${name} PROPERTIES ENVIRONMENT "${environment}" FIXTURES_SETUP ${name})
    if(arg_NEEDS)
        set_tests_properties(${name} PROPERTIES FIXTURES_REQUIRED "${arg_NEEDS}")
    endif()
    if(arg_STOPS)
        string(REGEX REPLACE "([][.*+?^$(){}|])" "\\\\\\1" pattern "${arg_STOPS}")
        string(REPLACE " " "[ \n]+" pattern "${pattern}")
        set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${pattern}")
    endif()
endfunction()

# An author's project, built as an author builds it, with the preset. Its sources check the standards they compile with,
# and its program uses each library and asset, so linking fails if one is missing.
check(project SCRIPT [=[
cmake -S "$TESTS/project" --preset v5 -B project
cmake --build project
# The compiler's own include folders are in compile_commands.json, for clangd
grep -q "include/c++" project/compile_commands.json
]=])

# Rebuild a missing binary without modifying any inputs.
check(program-artifacts NEEDS project SCRIPT [=[
test -s project/programs/robot.elf
test -s project/programs/robot.bin
rm project/programs/robot.bin
cmake --build project --target v5-bin-robot
test -s project/programs/robot.bin
]=])

# The libraries from v5_library, installed as source, for the tests below to build. The robot folder, which none of
# them names, doesn't ship. The test platform goes in too, so that each library's file finds it there, as a library's
# recipe would have rz-pros installed.
check(install NEEDS project SCRIPT [=[
cmake --install project --prefix install
test ! -e install/share/greeter/src/robot
test ! -e install/include/greeter/robot
test ! -e install/share/punctuation/src/main.cpp
cp -R "$TESTS/platform/share" install/
]=])

# Each library installs as its own component, so a repository of several libraries can package each one apart
check(install-component NEEDS project SCRIPT [=[
cmake --install project --prefix install-greeter --component greeter
test -f install-greeter/share/cmake/greeter/greeterConfig.cmake
test -f install-greeter/share/greeter/static/greeter/signature.txt
test ! -e install-greeter/share/punctuation
test ! -e install-greeter/include/punctuation
]=])

# A team's project compiles the installed libraries from their files, with its own settings, which its consumer/ and
# greeter's sources check
check(consumer NEEDS install SCRIPT [=[
cmake -S "$TESTS/consumer" -B consumer -G Ninja --toolchain "$TOOLCHAIN" -DCMAKE_PREFIX_PATH="$PWD/install"
cmake --build consumer
]=])

# Each installed library builds in its own fresh consumer, including standalone public headers.
check(check-library NEEDS install SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install"
]=])

# A named check selects only that library.
check(check-library-only NEEDS check-library SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install" sign > only-sign.log
grep -q "Checked sign$" only-sign.log
if grep -q "Checked greeter$" only-sign.log; then exit 1; fi
]=])

check(check-library-missing NEEDS install STOPS "found no library nothing from v5_library" SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install" nothing
]=])

# Another prefix checked from the same folder is checked itself, not the first one again
check(check-library-again NEEDS check-library-only STOPS "error: #error broken" SCRIPT [=[
rm -rf install-broken
cp -R install install-broken
echo '#error broken' >> install-broken/include/Sign/stamp/stamp.hpp
v5-cmake check-library --prefix "$PWD/install-broken" sign
]=])

# Libraries that build in their author's project but not in a team's
check(leaky SCRIPT [=[
cmake -S "$TESTS/leaky" -B leaky -G Ninja --toolchain "$TOOLCHAIN"
cmake --build leaky --target unbuilt definitions
cmake --install leaky --prefix install-leaky
]=])

check(leaky-dependency NEEDS leaky STOPS "leaky doesn't build on V5 in a project of its own" SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install-leaky" leaky
]=])

# The library's sources compile in the check too, not only its headers
check(leaky-sources NEEDS leaky STOPS "secret.hpp: No such file" SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install-leaky" unbuilt
]=])

# Directory definitions are available to the author but are not part of the installed library.
check(leaky-definitions NEEDS leaky STOPS "error: #error AUTHOR_DEFINITION is required" SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install-leaky" definitions
]=])

# Headers compile with the standard their library says it needs
check(leaky-standard NEEDS leaky STOPS "'expected' in namespace 'std' does not name a template type" SCRIPT [=[
v5-cmake check-library --prefix "$PWD/install-leaky" understated
]=])

# Each mistakes/cases/<mistake>.cmake starts with either
#
#   # Stops: <message>         something that would break a library in a team's project, so configuring with it
#                              stops with message
#   # Configures: <why>        something like a mistake that's fine, so configuring with it works
file(GLOB mistakes RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}/mistakes/cases" CONFIGURE_DEPENDS mistakes/cases/*.cmake)
foreach(file IN LISTS mistakes)
    cmake_path(GET file STEM mistake)
    file(STRINGS "mistakes/cases/${file}" expected REGEX "^# (Stops|Configures)" LIMIT_COUNT 1)
    if(expected MATCHES "^# Stops: (.*)")
        set(stops STOPS "${CMAKE_MATCH_1}")
    elseif(expected MATCHES "^# Configures")
        set(stops "")
    else()
        message(FATAL_ERROR "mistakes/cases/${file} needs a comment saying what it does: # Stops: <message>, or "
            "# Configures: <why>.")
    endif()
    # find_package finds the libraries the install test installed
    check(mistakes/${mistake} ${stops} SCRIPT "
cmake -S \"$TESTS/mistakes\" -B mistakes/${mistake} -G Ninja --toolchain \"$TOOLCHAIN\" -DMISTAKE=${mistake} \\
    -DCMAKE_PREFIX_PATH=\"$PWD/install\"
")
endforeach()
# It finds the installed greeter
set_tests_properties(mistakes/target-collision PROPERTIES FIXTURES_REQUIRED install)

check(transitive-standards NEEDS mistakes/program-below-library mistakes/program-below-indirect
        mistakes/library-below-dependency SCRIPT [=[
cmake --build mistakes/program-below-library --target robot
cmake --build mistakes/program-below-indirect --target robot
cmake --build mistakes/library-below-dependency --target mistake
]=])

check(shared-source-install NEEDS mistakes/shared-source SCRIPT [=[
cmake --install mistakes/shared-source --prefix shared-source-install
cmp shared-source-install/share/mistake/src/mistake.cpp shared-source-install/share/copy/src/mistake.cpp
]=])

# An asset name that isn't one fails to link, as an undefined v5::asset
check(asset-typo NEEDS mistakes/asset-typo SCRIPT [=[
cmake --build mistakes/asset-typo 2>&1 | tee /dev/stderr | grep -q "undefined reference to .* v5::asset<"
]=])

# A library also builds with the host's compiler, assets included, for its tests from v5_test
check(host SCRIPT [=[
cmake -S "$TESTS/host" -B host -G Ninja -DBUILD_TESTING=ON
cmake --build host
host/counter-test
# v5_test registers the test with CTest too
ctest --test-dir host --output-on-failure | tee host-ctest.log
grep -q "100% tests passed" host-ctest.log
]=])

check(host-check NEEDS host SCRIPT [=[
cmake --install host --prefix install-host
cat >> install-host/share/cmake/counter/counterConfig.cmake <<'EOF'
if(NOT V5_TOOLCHAIN AND DEFINED ENV{CMAKE_TOOLCHAIN_FILE})
    message(FATAL_ERROR "The host consumer inherited CMAKE_TOOLCHAIN_FILE")
endif()
EOF
CMAKE_TOOLCHAIN_FILE="$TESTS/host/foreign-toolchain.cmake" v5-cmake check-library --prefix "$PWD/install-host" --host
]=])

# Assets still link with link-time optimization, with each function compiled apart
check(host-lto SCRIPT [=[
cmake -S "$TESTS/host" -B host-lto -G Ninja -DBUILD_TESTING=ON "-DCMAKE_CXX_FLAGS=-flto -flto-partition=max"
cmake --build host-lto
host-lto/counter-test
grep -A1 -- -fno-lto host-lto/compile_commands.json | grep '"file"' | grep -q counter-assets.cpp
]=])

# A program doesn't build with the host's compiler
check(host-program STOPS "v5_program(robot) is a program for V5, but this build doesn't use the V5 toolchain" SCRIPT [=[
cmake -S "$TESTS/mistakes" -B host-program -G Ninja -DMISTAKE=no-platform
]=])

check(host-tests-off SCRIPT [=[
cmake -S "$TESTS/host" -B host-tests-off -G Ninja
cmake --build host-tests-off
test ! -e host-tests-off/counter-test
]=])

check(host-tests-on-v5 STOPS "v5_test(counter-test) is a test that runs on this computer, but this build uses the V5 toolchain" SCRIPT [=[
cmake -S "$TESTS/host" -B host-tests-on-v5 -G Ninja --toolchain "$TOOLCHAIN" -DBUILD_TESTING=ON
]=])

check(cross-project-tests SCRIPT [=[
mkdir -p cross-test-source
cat > cross-test-source/CMakeLists.txt <<'EOF'
cmake_minimum_required(VERSION 4.0)
project(cross-tests C CXX)
option(BUILD_TESTING "Build tests" OFF)
include(CTest)
find_package(v5-cmake REQUIRED)
add_test(NAME cross-project-test COMMAND "${CMAKE_COMMAND}" -E true)
EOF
cmake -S cross-test-source -B cross-tests -G Ninja --toolchain "$TOOLCHAIN" -DBUILD_TESTING=ON
ctest --test-dir cross-tests --no-tests=error
]=])

check(local-library SCRIPT [=[
cmake -E rm -rf local-source local local-install
cp -R "$TESTS/local" local-source
cmake -S local-source -B local -G Ninja --toolchain "$TOOLCHAIN"
cmake --build local --target first
test -s local/programs/first.elf
test -s local/programs/first.bin
test ! -e local/programs/second.bin
cmake --build local
test -s local/programs/second.elf
test -s local/programs/second.bin
rm local/programs/second.bin
cmake --build local --target v5-bin-second
test -s local/programs/second.bin
printf 'Updated local asset bytes\n' > local-source/asset.txt
cp local/programs/first.bin before.bin
cmake --build local
if cmp -s before.bin local/programs/first.bin; then exit 1; fi
cmake --install local --prefix local-install
test ! -e local-install
]=])

# A platform's package fills in v5-platform-config.cmake.in, and find_package(v5-platform) then finds the platform: here
# a stand-in, whose config makes a platform with v5_platform
check(platform-config SCRIPT [=[
rm -rf platform-prefix
mkdir -p platform-prefix/share/v5-platform platform-prefix/share/stand-in
sed -e s/@PLATFORM@/stand-in/g -e s/@PLATFORM_PACKAGE@/stand-in/g -e s/@PLATFORM_TARGET@/stand-in::kernel/g \
    "$CONDA_PREFIX/share/v5-cmake/v5-platform-config.cmake.in" > platform-prefix/share/v5-platform/v5-platform-config.cmake
printf 'find_package(v5-cmake REQUIRED)\nadd_library(stand-in::kernel INTERFACE IMPORTED)\nv5_platform(stand-in::kernel)\n' \
    > platform-prefix/share/stand-in/stand-in-config.cmake
cmake -S "$TESTS/platform-config" -B platform-config -DCMAKE_PREFIX_PATH="$CONDA_PREFIX;$PWD/platform-prefix"
]=])

# Without the platform's package, finding v5-platform says which is missing
check(platform-config-missing NEEDS platform-config STOPS "provided by \"stand-in\"" SCRIPT [=[
rm -rf platform-prefix-missing
mkdir -p platform-prefix-missing/share
cp -R platform-prefix/share/v5-platform platform-prefix-missing/share/
cmake -S "$TESTS/platform-config" -B platform-config-missing -DCMAKE_PREFIX_PATH="$CONDA_PREFIX;$PWD/platform-prefix-missing"
]=])

check(driver-host SCRIPT [=[
cmake -E rm -rf driver-host
cp -R "$TESTS/host" driver-host
cd driver-host
touch pixi.toml
export PIXI_PROJECT_MANIFEST="$PWD/pixi.toml" PIXI_ENVIRONMENT_NAME=host
v5-cmake configure --mode host
grep -Fx 'BUILD_TESTING:BOOL=OFF' build/host/CMakeCache.txt
v5-cmake configure --mode host -DBUILD_TESTING=ON -DNAME=first '-DNAME:STRING=second; x=y'
grep -Fx 'NAME:STRING=second; x=y' build/host/CMakeCache.txt
v5-cmake configure --mode host
grep -Fx 'BUILD_TESTING:BOOL=ON' build/host/CMakeCache.txt
grep -Fx 'NAME:STRING=second; x=y' build/host/CMakeCache.txt
if v5-cmake test -DBUILD_TESTING=OFF; then exit 1; fi
v5-cmake configure --mode host -DBUILD_TESTING=OFF
v5-cmake test -DTEST_VALUE=enabled -R counter
test -x build/host/counter-test
grep -Fx 'TEST_VALUE:UNINITIALIZED=enabled' build/host/CMakeCache.txt
if v5-cmake test -R '^missing-test$' > empty-test.log 2>&1; then exit 1; fi
grep -F 'No tests were found' empty-test.log
]=])

# Test a clean host configure, an explicit nested compiler probe, and a CTest process.
check(driver-host-toolchain SCRIPT [=[
cmake -E rm -rf driver-host-toolchain
cp -R "$TESTS/host" driver-host-toolchain
cd driver-host-toolchain
touch pixi.toml
cat >> CMakeLists.txt <<'EOF'
set(CMAKE_TRY_COMPILE_NO_PLATFORM_VARIABLES TRUE)
try_compile(host_probe PROJECT host_probe SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/toolchain-probe"
    TARGET probe NO_CACHE OUTPUT_VARIABLE output)
unset(CMAKE_TRY_COMPILE_NO_PLATFORM_VARIABLES)
if(NOT host_probe)
    message(FATAL_ERROR "Nested host compiler probe failed:\n${output}")
endif()
if(BUILD_TESTING)
    add_test(NAME host-environment COMMAND "${CMAKE_COMMAND}" -P "${CMAKE_CURRENT_SOURCE_DIR}/check-environment.cmake")
endif()
EOF
export PIXI_PROJECT_MANIFEST="$PWD/pixi.toml" PIXI_ENVIRONMENT_NAME=host
export CMAKE_TOOLCHAIN_FILE="$PWD/foreign-toolchain.cmake"
v5-cmake configure --mode host
v5-cmake test -R '^host-environment$'
]=])
