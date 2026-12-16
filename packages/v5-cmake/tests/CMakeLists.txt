# v5-cmake's tests, which its recipe runs with v5-cmake installed. Each test is a shell script, which stops at the first
# command that fails. It runs in the build folder, with $TESTS for this folder, $TOOLCHAIN for the V5 toolchain file,
# $CHECK for check-library.cmake and $NEW for new.cmake. Each mistakes/cases/<mistake>.cmake is a test too, which its comment describes.
# Configure again after changing a comment: the build folder reads them then.
cmake_minimum_required(VERSION 4.0)
project(v5-cmake-tests NONE)
enable_testing()

set(share "$ENV{CONDA_PREFIX}/share/v5-cmake")
set(environment "TESTS=${CMAKE_CURRENT_SOURCE_DIR}" "TOOLCHAIN=$ENV{CONDA_PREFIX}/share/v5-toolchain/toolchain.cmake"
    "CHECK=${share}/check-library.cmake" "NEW=${share}/new.cmake")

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

# The libraries from v5_library, installed as source, for the tests below to build. The robot folder, which none of
# them names, doesn't ship. The test platform goes in too, so that each library's file finds it there, as a library's
# recipe would have rz-pros installed.
check(install NEEDS project SCRIPT [=[
cmake --install project --prefix install
test ! -e install/share/greeter/src/robot
test ! -e install/include/greeter/robot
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

# Each installed library builds in a project of its own, as the check in a library's recipe does. check-library builds
# in v5-check/ of the folder it runs in, so the checks of a library run one after another.
check(check-library NEEDS install SCRIPT [=[
cmake -DPREFIX="$PWD/install" -P "$CHECK"
]=])

# LIBRARIES checks only the libraries named
check(check-library-only NEEDS check-library SCRIPT [=[
cmake -DPREFIX="$PWD/install" -DLIBRARIES=sign -P "$CHECK" > only-sign.log
grep -q "Checked sign$" only-sign.log
if grep -q "Checked greeter$" only-sign.log; then exit 1; fi
]=])

check(check-library-missing NEEDS install STOPS "found no library nothing from v5_library" SCRIPT [=[
cmake -DPREFIX="$PWD/install" -DLIBRARIES=nothing -P "$CHECK"
]=])

# Another prefix checked from the same folder is checked itself, not the first one again
check(check-library-again NEEDS check-library-only STOPS "error: #error broken" SCRIPT [=[
rm -rf install-broken
cp -R install install-broken
echo '#error broken' >> install-broken/include/Sign/stamp/stamp.hpp
cmake -DPREFIX="$PWD/install-broken" -DLIBRARIES=sign -P "$CHECK"
]=])

# Libraries that build in their author's project but not in a team's
check(leaky SCRIPT [=[
cmake -S "$TESTS/leaky" -B leaky -G Ninja --toolchain "$TOOLCHAIN"
cmake --install leaky --prefix install-leaky
]=])

check(leaky-dependency NEEDS leaky STOPS "leaky doesn't build on V5 in a project of its own" SCRIPT [=[
cmake -DPREFIX="$PWD/install-leaky" -DLIBRARIES=leaky -P "$CHECK"
]=])

# The library's sources compile in the check too, not only its headers
check(leaky-sources NEEDS leaky STOPS "secret.hpp: No such file" SCRIPT [=[
cmake -DPREFIX="$PWD/install-leaky" -DLIBRARIES=unbuilt -P "$CHECK"
]=])

# Headers compile with the standard their library says it needs
check(leaky-standard NEEDS leaky STOPS "'expected' in namespace 'std' does not name a template type" SCRIPT [=[
cmake -DPREFIX="$PWD/install-leaky" -DLIBRARIES=understated -P "$CHECK"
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

# An asset name that isn't one fails to link, as an undefined v5::asset
check(asset-typo NEEDS mistakes/asset-typo SCRIPT [=[
cmake --build mistakes/asset-typo 2>&1 | tee /dev/stderr | grep -q "undefined reference to .* v5::asset<"
]=])

# A library also builds with the host's compiler, assets included, for its tests from v5_test
check(host SCRIPT [=[
cmake -S "$TESTS/host" -B host -G Ninja
cmake --build host
host/counter-test
]=])

check(host-check NEEDS host SCRIPT [=[
cmake --install host --prefix install-host
cmake -DPREFIX="$PWD/install-host" -DHOST=ON -P "$CHECK"
]=])

# Assets still link with link-time optimization, with each function compiled apart
check(host-lto SCRIPT [=[
cmake -S "$TESTS/host" -B host-lto -G Ninja "-DCMAKE_CXX_FLAGS=-flto -flto-partition=max"
cmake --build host-lto
host-lto/counter-test
grep -A1 -- -fno-lto host-lto/compile_commands.json | grep '"file"' | grep -q counter-assets.cpp
]=])

# A program doesn't build with the host's compiler
check(host-program STOPS "v5_program(robot) is a program for V5, but this build doesn't use the V5 toolchain" SCRIPT [=[
cmake -S "$TESTS/mistakes" -B host-program -G Ninja -DMISTAKE=no-platform
]=])

# new.cmake fills each placeholder in the names of files and folders and in text files, keeps hidden files, empty
# folders and permissions, and copies a file it can't read as text as it is
check(new SCRIPT [=[
rm -rf new-template new
mkdir -p "new-template/{{name}}" new-template/empty
printf '{{name}} is in {{package}}; [[kept]] \\n\n' > "new-template/{{name}}/{{package}}.txt"
echo '{{name}}' > new-template/.hidden
printf '#!/bin/sh\necho {{name}}\n' > new-template/run.sh
chmod +x new-template/run.sh
printf 'a\0{{name}}' > new-template/binary
cmake -DTEMPLATE=new-template -DDESTINATION=new -DNAME=MyBot -P "$NEW"
test "$(cat new/MyBot/mybot.txt)" = 'MyBot is in mybot; [[kept]] \n'
test "$(cat new/.hidden)" = MyBot
test -x new/run.sh
grep -q "echo MyBot" new/run.sh
test -d new/empty
cmp new-template/binary new/binary
]=])

# new.cmake doesn't create into a folder that has files, even hidden ones
check(new-not-empty STOPS "new.cmake can't create MyBot in" SCRIPT [=[
rm -rf empty-template full
mkdir empty-template full
touch full/.hidden
cmake -DTEMPLATE=empty-template -DDESTINATION=full -DNAME=MyBot -P "$NEW"
]=])

# The library template builds with its placeholders filled in, runs its test, and packages, also as header-only
check(template SCRIPT [=[
rm -rf units
cmake -DTEMPLATE="$CONDA_PREFIX/share/v5-cmake/templates/library" -DDESTINATION=units -DNAME=units -P "$NEW"
grep -q "name: units" units/recipe/recipe.yaml
# Its environment and recipe start on this version
grep -q 'v5-cmake = "~=[0-9]' units/pixi.toml
test "$(grep -c 'v5-cmake ~=[0-9]' units/recipe/recipe.yaml)" = 2
cmake -S units --preset test
cmake --build units/build
units/build/units-test
cmake -S units -B units/package -G Ninja
cmake --install units/package --prefix units-install
cmake -DPREFIX="$PWD/units-install" -DHOST=ON -P "$CHECK"
sed -i 's/ SOURCES src\/units//' units/cmake/units.cmake
rm -r units/src units/test
cmake -S units -B units/header-only -G Ninja
cmake --install units/header-only --prefix header-only-install
test ! -e header-only-install/share/units/src
cmake -DPREFIX="$PWD/header-only-install" -DHOST=ON -P "$CHECK"
]=])
