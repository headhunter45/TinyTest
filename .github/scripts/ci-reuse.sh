#!/usr/bin/env bash
# Lets CI skip work that an earlier run already did for the same files and options.
#
#   ci-reuse.sh check    Sets the step outputs "tree" and "skip". skip=true means CHECK_KEY
#                        already passed on SHA, or on a parent of SHA or the head of its pull
#                        request with identical files (a merge, squash or rebase that changed
#                        nothing else), and PACKAGE, if set, still exists.
#   ci-reuse.sh record   Marks CHECK_KEY as passed on SHA.
#
# CHECK_KEY names the build options (os, build type, ...). Everything else that affects a
# build, this workflow included, is part of the commit.
#
# Required env: GH_TOKEN, GITHUB_REPOSITORY, SHA, CHECK_KEY
# Optional env: PACKAGE (artifact name prefix; the full name is PACKAGE-<tree>)
set -euo pipefail
: "${GH_TOKEN:?}" "${GITHUB_REPOSITORY:?}" "${SHA:?}" "${CHECK_KEY:?}"

find_artifact() {
  # Artifacts uploaded by forks are ignored: they are not trusted for releases.
  gh api "repos/${GITHUB_REPOSITORY}/actions/artifacts?name=$1&per_page=100" --jq \
    '[.artifacts[] | select(.expired | not)
      | select(.workflow_run.head_repository_id == .workflow_run.repository_id)][0].id // empty'
}

# The commits whose results count for SHA: itself, its parents, and the head of the pull
# request it came from. A squash or rebase makes new commits, so those heads are not parents.
candidates() {
  git rev-list --no-walk --parents "${SHA}" | tr ' ' '\n'
  gh api "repos/${GITHUB_REPOSITORY}/commits/${SHA}/pulls" --jq \
    '.[] | select(.head.repo.full_name == .base.repo.full_name) | .head.sha' || true
}

tree_of() {
  git rev-parse -q --verify "$1^{tree}" 2>/dev/null ||
    gh api "repos/${GITHUB_REPOSITORY}/git/commits/$1" --jq .tree.sha
}

case "${1:?check or record}" in
  check)
    tree="$(git rev-parse "${SHA}^{tree}")"
    skip=false
    for commit in $(candidates); do
      [[ "$(tree_of "${commit}")" == "${tree}" ]] || continue
      state="$(gh api "repos/${GITHUB_REPOSITORY}/commits/${commit}/status?per_page=100" \
        --jq "[.statuses[] | select(.context == \"${CHECK_KEY}\")][0].state // empty")"
      if [[ "${state}" == success ]]; then
        echo "${CHECK_KEY} already passed for these files on ${commit}."
        skip=true
        break
      fi
    done
    if [[ "${skip}" == true && -n "${PACKAGE:-}" && -z "$(find_artifact "${PACKAGE}-${tree}")" ]]; then
      echo "The package ${PACKAGE}-${tree} is gone, so it has to be built again."
      skip=false
    fi
    printf 'tree=%s\nskip=%s\n' "${tree}" "${skip}" | tee -a "${GITHUB_OUTPUT:-/dev/null}"
    ;;
  record)
    # Pull requests from forks get a read-only token. Their results are simply not reused.
    gh api -X POST "repos/${GITHUB_REPOSITORY}/statuses/${SHA}" --silent \
      -f state=success -f context="${CHECK_KEY}" -f description="Passed" \
      -f target_url="${GITHUB_SERVER_URL:-https://github.com}/${GITHUB_REPOSITORY}/actions/runs/${GITHUB_RUN_ID:-}" \
      || echo "::notice::Could not record ${CHECK_KEY}; this result will not be reused."
    ;;
esac
