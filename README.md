# TinyTest

[![CI](https://github.com/headhunter45/TinyTest/actions/workflows/ci.yml/badge.svg?branch=develop)](https://github.com/headhunter45/TinyTest/actions/workflows/ci.yml)

A small C++17 unit testing library. A suite is one function and a table of inputs and expected results.

```cpp
#include <tinytest.h>

#include <iostream>

int add(int a, int b) { return a + b; }

int main() {
  using namespace TinyTest;
  auto suite = MakeTestSuite("add(int, int)", add, {
      MakeTest("should add two positive numbers", 5, std::make_tuple(2, 3)),
      MakeTest("should add a negative number", -1, std::make_tuple(2, -3)),
  });
  TestResults results = ExecuteSuite(suite);
  PrintResults(std::cout, results);
  return results.Failed() + results.Errors() > 0 ? 1 : 0;
}
```

Suites and tests can also have their own compare function, setup and teardown, and can be disabled. Failure messages print containers, tuples and strings readably.

## Use it in your project

With CMake 3.21 or later:

```cmake
include(FetchContent)
FetchContent_Declare(TinyTest
  GIT_REPOSITORY https://github.com/headhunter45/TinyTest.git
  GIT_TAG develop) # Better: the tag or commit you tested with.
FetchContent_MakeAvailable(TinyTest)
target_link_libraries(my_tests PRIVATE TinyTest::tinytest)
```

An installed or downloaded package works with `find_package(TinyTest REQUIRED)` and the same target. Installed headers can also be included as `<tinytest/tinytest.h>`.

### Together with cpp-utils

TinyTest prints values with [cpp-utils](https://github.com/headhunter45/cpp-utils). If your project also uses cpp-utils, add cpp-utils first: TinyTest then uses your copy instead of downloading its own.

The [examples](examples/) show each way of using TinyTest as a small project.

## Build and test

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

| Option | Default | What it does |
| --- | --- | --- |
| `TINYTEST_BUILD_TESTS` | on, unless embedded | Builds the tests |
| `TINYTEST_BUILD_SHARED_LIBS` | off | Builds a shared library |
| `TINYTEST_INSTALL` | on, unless embedded | Adds the install and package targets |
| `TINYTEST_USE_SYSTEM_CPPUTILS` | off | Uses an installed cpp-utils instead of downloading it |
| `TINYTEST_WARNINGS_AS_ERRORS` | on, unless embedded | Treats warnings as errors |

## Documentation

- [Modernization plan](docs/plans/modernization.md)
- [Releasing](docs/releasing.md)
- [Changelog](CHANGELOG.md)
- API reference: run `doxygen`, then open `build/docs/html/index.html`

## Tasks

Work is tracked with [Open Tasks](https://github.com/headhunter45/opentasks) in `.ot/tasks`. List it with `./oat task list` (`oat.bat` on Windows), and read one task with `./oat task show <id>`.

## License

MIT. See [LICENSE](LICENSE).
