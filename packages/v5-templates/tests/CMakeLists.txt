cmake_minimum_required(VERSION 4.0)
project(v5-templates-tests NONE)
enable_testing()

set(environment
    "NEW=$ENV{CONDA_PREFIX}/share/v5-templates/new.cmake")

function(check name)
    cmake_parse_arguments(PARSE_ARGV 1 arg "" "STOPS;SCRIPT" "")
    set(script "${CMAKE_CURRENT_BINARY_DIR}/${name}.sh")
    file(WRITE "${script}" "${arg_SCRIPT}")
    add_test(NAME ${name} COMMAND sh -xe "${script}")
    set_tests_properties(${name} PROPERTIES ENVIRONMENT "${environment}")
    if(arg_STOPS)
        set_tests_properties(${name} PROPERTIES PASS_REGULAR_EXPRESSION "${arg_STOPS}")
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

# The library template builds with its placeholders filled in, runs its test, and packages, also as header-only
check(template SCRIPT [=[
rm -rf units
cmake -DTEMPLATE="$CONDA_PREFIX/share/v5-templates/templates/library-host" -DDESTINATION=units -DNAME=units -P "$NEW"
grep -q "name: units" units/recipe/recipe.yaml
# Its environment and recipe start on this version
grep -q 'v5-cmake = ">=[0-9]' units/pixi.toml
test "$(grep -c 'v5-cmake >=[0-9]' units/recipe/recipe.yaml)" = 2
cmake -S units --preset test
cmake --build units/build
units/build/units-test
cmake -S units -B units/package -G Ninja
cmake --install units/package --prefix units-install
v5-cmake check-library --prefix "$PWD/units-install" units
v5-cmake check-library --prefix "$PWD/units-install" units --toolchain "$CONDA_PREFIX/share/v5-toolchain/toolchain.cmake"
sed -i 's/ SOURCES src\/units//' units/cmake/units.cmake
rm -r units/src units/test
cmake -S units -B units/header-only -G Ninja
cmake --install units/header-only --prefix header-only-install
test ! -e header-only-install/share/units/src
v5-cmake check-library --prefix "$PWD/header-only-install" units
v5-cmake check-library --prefix "$PWD/header-only-install" units --toolchain "$CONDA_PREFIX/share/v5-toolchain/toolchain.cmake"
]=])
