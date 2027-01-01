#!/usr/bin/env bash
# Checks that TAG can be released and downloads the packages CI built for it into dist/.
# Nothing is built here and nothing is changed on GitHub.
#
# Required env: GH_TOKEN, GITHUB_REPOSITORY, TAG
# Writes dist/<packages>, dist/SHA256SUMS and release-notes.md.
set -euo pipefail
: "${GH_TOKEN:?}" "${GITHUB_REPOSITORY:?}" "${TAG:?}"

fail() {
  echo "::error title=Cannot release ${TAG}::$1"
  exit 1
}

[[ "${TAG}" =~ ^v([0-9]+\.[0-9]+\.[0-9]+)(-rc\.?[0-9]+)?$ ]] ||
  fail "Tags look like v1.2.3 or v1.2.3-rc.1."
version="${BASH_REMATCH[1]}"
sha="$(git rev-parse -q --verify "refs/tags/${TAG}^{commit}")" || fail "The tag does not exist."
git merge-base --is-ancestor "${sha}" origin/develop || fail "The tag is not on develop."

project_version="$(git show "${sha}:CMakeLists.txt" | sed -nE 's/^ +VERSION ([0-9.]+).*/\1/p' | head -n 1)"
[[ "${project_version}" == "${version}" ]] ||
  fail "CMakeLists.txt at the tag says ${project_version}, not ${version}."

git show "${sha}:CHANGELOG.md" |
  awk -v v="## [${version}]" 'index($0, "## ") == 1 { on = index($0, v) == 1; next } on' > release-notes.md
grep -q '[^[:space:]]' release-notes.md || fail "CHANGELOG.md has no '## [${version}]' section."

state="$(gh api "repos/${GITHUB_REPOSITORY}/commits/${sha}/status?per_page=100" \
  --jq '[.statuses[] | select(.context == "ci/gate")][0].state // "missing"')"
[[ "${state}" == success ]] || fail "CI has not passed on ${sha} (ci/gate is ${state})."

tree="$(git rev-parse "${sha}^{tree}")"
mkdir -p dist
for os in ubuntu-latest macos-latest windows-latest; do
  name="package-${os}-${tree}"
  id="$(gh api "repos/${GITHUB_REPOSITORY}/actions/artifacts?name=${name}&per_page=100" --jq \
    '[.artifacts[] | select(.expired | not)
      | select(.workflow_run.head_repository_id == .workflow_run.repository_id)][0].id // empty')"
  [[ -n "${id}" ]] || fail "The ${os} package has expired. Run the CI workflow on develop, then try again."
  gh api "repos/${GITHUB_REPOSITORY}/actions/artifacts/${id}/zip" > package.zip
  unzip -q -o package.zip -d dist
  rm package.zip
done
(cd dist && sha256sum -- * > SHA256SUMS && cat SHA256SUMS)
echo "sha=${sha}" >> "${GITHUB_OUTPUT:-/dev/null}"
