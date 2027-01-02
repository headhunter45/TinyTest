# Releasing TinyTest

CI builds and tests every commit on `develop`, `main`, `release/**` and pull requests, on Linux, macOS and Windows. A release publishes the packages from that run. It builds nothing.

## Steps

1. On `develop`, set the version in `CMakeLists.txt` and rename the top section of `CHANGELOG.md` to match, for example `## [1.2.0] - 2027-02-01`. Merge that and wait for the **CI gate** job to pass.
2. Tag that commit and push the tag:

   ```bash
   git tag v1.2.0 && git push origin v1.2.0
   ```

3. On GitHub, run the **Release** workflow from `develop` and enter the tag.

The workflow checks the tag, the version and the changelog, and that CI passed. Then it moves `main` forward to the tag, creates `release/v1.2.0`, and publishes the packages with a `SHA256SUMS` file. The notes come from the changelog.

Tags such as `v1.2.0-rc.1` make a pre-release. They use the `1.2.0` version and changelog section, and leave `main` alone.

## Releasing together with cpp-utils

TinyTest downloads cpp-utils at the tag or commit in `TINYTEST_CPPUTILS_TAG` (`CMakeLists.txt`). The tests of cpp-utils download TinyTest the same way. Release cpp-utils first, set `TINYTEST_CPPUTILS_TAG` to its release tag, then release TinyTest.

Merge pull requests that other repositories point at with a merge commit. Squashing or rebasing creates new commits, and the old ones can disappear.

## How builds are reused

Each finished CI job sets a commit status named after its options, such as `ci/ubuntu-latest/Release`. Before building, a job looks for that status on the commit, its parents and the head of its pull request. If one of them has exactly the same files and passed, the job skips the build. So merging a pull request that is up to date with `develop` builds nothing, whether you merge, squash or rebase.

Packages are stored under the ID of the commit's file tree, and kept for 90 days. If a package has expired, run the **CI** workflow by hand on `develop`; it rebuilds only what is missing.

Pull requests from forks are built, but cannot set statuses, so their results are not reused. The release workflow ignores packages built by forks.

## If the release stops

- **The tag is not on develop**, **the version does not match** or **no changelog section**: fix it on `develop`, then delete the tag and tag the new commit.
- **CI has not passed**: run the **CI** workflow on `develop` and wait for it.
- **The push to `main` is rejected**: `main` has commits that `develop` lacks, or a branch rule blocks the workflow. Merge `main` into `develop`, or check the repository's rulesets: they accept commits on `main` and `release/` only if **CI gate** passed.
