# Modernization plan for TinyTest

## Decisions

**Stay on C++17 for users.** Test libraries are used by projects that cannot always move. The best reason for C++20 would be `std::source_location`, but `__builtin_FILE()` and `__builtin_LINE()` default arguments do the same in C++17 with GCC, Clang and MSVC 2019 16.6 or later. Everything else planned here is possible in C++17 too.

**Keep cpp-utils; do not add Abseil or Boost.** TinyTest needs one thing from cpp-utils: `PrettyPrint`, for failure messages.

| Option | For | Against |
| --- | --- | --- |
| cpp-utils | One small library, already works, ours to change | Gaps in what it can print |
| Abseil | `AbslStringify` and `StrCat` are well tested | No public printer for containers and tuples; large to download and build |
| Boost | PFR prints plain structs without any setup | Large, and still no printer for everything we need |
| Own copy inside TinyTest | No dependency | Two copies to maintain, which is what we just removed |

If printing plain structs becomes important, PFR is available on its own, without the rest of Boost. What TinyTest needs from cpp-utils is planned in [its own repository](https://github.com/headhunter45/cpp-utils/blob/develop/docs/plans/tinytest-support.md).

## Order of work

TinyTest stays at 0.x for now, so breaking changes can go into any 0.x release with a changelog entry.

### No breaking changes

1. Report the file and line of a failing test.
2. Make the input tuple optional for functions without parameters.
3. Run several suites in one call.
4. Fix `InterceptCout` for void functions, and test the parts of TinyTest that have no tests.
5. JUnit XML output, and an optional `TinyTest::main`.
6. Replace the old build scripts with CMake presets.

### Breaking changes

- Structs instead of tuples for tests and suites. The tuples have seven or so unnamed elements, which makes both the code and the compiler errors hard to read.
- Shared data between setup and teardown, if it is still wanted after that.
- Remove the old target name `tinytest_lib`.

## Living next to other libraries

- TinyTest and JTest share no namespace, target, option or include folder.
- TinyTest reuses `CPPUtils::pretty_print` when the project already has it, so there is only ever one copy in a build.
- Embedded in another project, TinyTest builds no tests and installs nothing.
