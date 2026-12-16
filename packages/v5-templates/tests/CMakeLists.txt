# v5-templates' tests, which its recipe runs with v5-templates installed. Each test is a shell script, which stops at the
# first command that fails. It runs in the build folder, with $TEMPLATES for the installed templates and $NEW for
# new.cmake.
cmake_minimum_required(VERSION 4.0)
project(v5-templates-tests NONE)
enable_testing()

set(share "$ENV{CONDA_PREFIX}/share/v5-templates")
set(environment "TEMPLATES=${share}/templates" "NEW=${share}/new.cmake")

# check(<name> [STOPS <message>] SCRIPT <script>)
#
#   STOPS   A message it passes only by printing, as a configure that fails with it does. The message may wrap where
#           it has spaces.
#   SCRIPT  The script it runs.
function(check name)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "STOPS;SCRIPT" "")
    # A file keeps the script as it is: CMake would split a command at its semicolons
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/scripts/${name}.sh" "${arg_SCRIPT}")
    add_test(NAME ${name} COMMAND sh -xe "scripts/${name}.sh" WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
    set_tests_properties(${name} PROPERTIES ENVIRONMENT "${environment}")
    if(arg_STOPS)
        string(REGEX REPLACE "([][.*+?^$(){}|])" "\\\\\\1" pattern "${arg_STOPS}")
        string(REPLACE " " "[ \n]+" pattern "${pattern}")
        set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${pattern}")
    endif()
endfunction()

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

# The recipe fills the version in both shared templates.
check(placeholders SCRIPT [=[
if grep -rE '@[A-Z0-9_]+@' "$TEMPLATES/project" "$TEMPLATES/library-host"; then exit 1; fi
]=])

# The library template without a platform builds and runs its tests as pixi run test does, packages as its recipe
# does, also as header-only, and passes the library check
check(library-host SCRIPT [=[
rm -rf units units-install header-only-install
cmake -DTEMPLATE="$TEMPLATES/library-host" -DDESTINATION=units -DNAME=units -P "$NEW"
grep -q "name: units" units/recipe/recipe.yaml
# Its environment and recipe start on this version
grep -q 'v5-cmake = "~=[0-9]' units/pixi.toml
test "$(grep -c 'v5-cmake ~=[0-9]' units/recipe/recipe.yaml)" = 2
cd units
PIXI_ENVIRONMENT_NAME=host cmake --preset test
PIXI_ENVIRONMENT_NAME=host cmake --build --preset test
PIXI_ENVIRONMENT_NAME=host ctest --preset test | tee ctest.log
grep -q "100% tests passed" ctest.log
cd ..
cmake -S units -B units/build/package -G Ninja
cmake --install units/build/package --prefix units-install
cmake -DPREFIX="$PWD/units-install" -DHOST=ON -P "$CONDA_PREFIX/share/v5-cmake/check-library.cmake"
sed -i 's/ SOURCES src\/units//' units/cmake/units.cmake
rm -r units/src units/tests units/build
cmake -S units -B units/build/header-only -G Ninja
cmake --install units/build/header-only --prefix header-only-install
test ! -e header-only-install/share/units/src
cmake -DPREFIX="$PWD/header-only-install" -DHOST=ON -P "$CONDA_PREFIX/share/v5-cmake/check-library.cmake"
]=])

# The project template's tests build and pass on this computer, which needs no platform
check(project-host SCRIPT [=[
rm -rf robot
cmake -DTEMPLATE="$TEMPLATES/project" -DDESTINATION=robot -DNAME=robot -P "$NEW"
cd robot
PIXI_PROJECT_MANIFEST="$PWD/pixi.toml" PIXI_ENVIRONMENT_NAME=host v5-cmake test
test -f build/host/compile_commands.json
test -f build/compile_commands.json
test ! -f CMakePresets.json
]=])
