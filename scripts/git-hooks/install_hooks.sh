#!/usr/bin/env sh
set -eu

REPO_ROOT="$(git rev-parse --show-toplevel)"
chmod +x "$REPO_ROOT/scripts/git-hooks/pre-commit"
git -C "$REPO_ROOT" config core.hooksPath scripts/git-hooks
echo "GUCEF git hooks installed (core.hooksPath = scripts/git-hooks)."
