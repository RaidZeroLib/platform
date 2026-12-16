# Validation in v5-cmake

Prefer native CMake errors for target names, target collisions, missing namespaced link targets, and unknown or unsupported compiler features. The helpers still check required arguments, paths used for globbing or installation, and plain library names. A missing plain library name otherwise becomes a linker argument. Program names also carry a reserved internal target prefix and a filename contract with the CLI.

## Checks that need the producer project

- Publication requires one declaration file per library and unique ownership of installed files. Downstream builds see the installed result and cannot reconstruct ownership. Keep the source and header boundaries explicit so installed paths match the layout used by the declaration.
- Check late additions of unshipped sources and direct project-only targets. An independent consumer replays the installed declaration, so it cannot see a source or link edge added later in the producer. The installed package also rejects an unrelated target with the package's name.
- Keep platform identity checks on the relevant helpers. CMake's compatible interface property enforces conflicting platform names transitively. The helper checks enforce that a program uses a registered platform and that a direct platform link on a library was declared through `PLATFORM`.
- Keep the declared C++ level check in CMake. A direct CMake probe with a C++17 executable and an indirect C++23 requirement produced C++23 compile flags even with `CXX_STANDARD_REQUIRED ON`. The `CXX_STANDARD` target property still read 17. The File API exposed the effective level after generation, so it cannot replace the early check for plain CMake calls. Python would still need the declared levels and CMake's link interface rules. The current check follows named link targets and explicit `cxx_std_*` requirements. CMake handles compiler support and generator-expression evaluation.

## Checks delegated to the consumer or renderer

The independent consumer tests compile installed sources and standalone headers. This catches code that relies on an author-only include path, compile definition, or implicitly discovered package. The producer no longer rejects a directory setting solely because it exists. Distribution checks that depend on declarations missing from the installed files stay in the producer. The remaining checks read the target's sources and direct links plus its shipping list. A Python pass would still need CMake to collect and serialize those properties before it could perform the same membership checks.

The Python asset renderer checks duplicate asset names as it builds the definitions. CMake still discovers asset files, rejects paths that cannot be shipped, records ownership, and tracks input files and generator changes so touching asset bytes rebuilds the target.

## Header installation probe

`FILE_SET HEADERS` installed nested headers and supported an interface-only target. For a static target, `install(TARGETS ... FILE_SET HEADERS ...)` also registered an archive install and failed a full install before build. `ARCHIVE EXCLUDE_FROM_ALL` fixed the full install and still registered an archive install for the archive's component. A separate interface target would avoid that rule while adding another target and leaving the ownership and path checks in place. Keep `install(FILES)` so both static and header-only libraries can install as source without building an archive.
