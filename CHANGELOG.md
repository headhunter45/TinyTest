# Changelog

## [0.1.1] - Unreleased

### Fixed

- `InterceptCout` takes any function, including lambdas, and its arguments as a tuple: `InterceptCout(print, std::make_tuple("a", 1))`. Before, a function with parameters did not compile. The arguments are no longer a `std::optional`; leave them out if there are none.
- `InterceptCout` restores `std::cout` when the function throws.

## [0.1.0] - 2027-01-01

### Added

- Packages for Linux, macOS and Windows, built and tested by CI, and a release workflow that publishes them.
- `TinyTest::tinytest` target for `find_package` and `FetchContent`. The old name `tinytest_lib` still works.
- Open Tasks for tracking work, and a modernization plan.
- `MakeTest` no longer needs an empty tuple for a function without parameters: `MakeTest("name", 42)`. Thanks to caokai674.

### Changed

- `tinytest.h` includes `<cpputils/pretty_print.h>`. An installed cpp-utils has to be 0.1.0 or later.
- Pretty printing comes from cpp-utils. A project that already uses cpp-utils shares its copy with TinyTest.
- Tests and suites are structs with named fields instead of tuples: `suite.tests[0].name` instead of `std::get<0>(std::get<2>(suite)[0])`. `TestTuple` is now called `TestCase`. Code that only uses `MakeTest`, `MakeTestSuite` and `ExecuteSuite` stays the same.
- A `TestSuite` holds its tests in a `std::vector`. `VectorTestSuite` is now another name for `TestSuite`.
- The build needs CMake 3.21 or later.

### Fixed

- `MakeTestSuite` with a braced list of tests compiles again without spelling out every argument.
- `Coalesce` copies the two functions it combines. Before, calling the result used variables that no longer existed.
- A suite stored in a variable no longer refers to tests that are gone.

### Removed

- The Bazel build.
