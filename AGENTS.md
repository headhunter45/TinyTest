# TinyTest

A small C++17 unit testing library: `tinytest.h`, `tinytest.cpp`, and its tests in `tinytest_test.cpp`. Plans are in `docs/plans/modernization.md`.

- It depends on cpp-utils only for `PrettyPrint`. cpp-utils uses TinyTest for its own tests. Keep the libraries themselves free of a cycle: cpp-utils must never link TinyTest outside its tests.
- `TINYTEST_CPPUTILS_TAG` in `CMakeLists.txt` names the cpp-utils release tag or commit. To try local changes to both: `cmake -S . -B build -DFETCHCONTENT_SOURCE_DIR_CPPUTILS=../cpp-utils`.
- Warnings are errors here, with MSVC `/W4` as well.

## Workflow

- Branch from `develop` as `feat/…`, `fix/…` or `tasks/…`, and open pull requests into `develop`. `main` only moves when a release is made.
- Tasks are in `.ot/tasks`; use `./oat`. See the skills in `.agents/skills`.
- Every change that users notice gets a line in `CHANGELOG.md`.
- CI skips builds that already passed with the same files and options. See `docs/releasing.md`.
