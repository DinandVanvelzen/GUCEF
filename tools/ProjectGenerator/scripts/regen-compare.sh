#!/bin/bash
# Compares the files two builds of ProjectGenerator generate, to show that a change of the generator leaves the output
# of a tree unchanged.
#
# usage: regen-compare.sh <old generator dir> <new generator dir> gucef [cache]
#        regen-compare.sh <old generator dir> <new generator dir> consumer <repository> <dir in it> [<script>]
#
# A generator dir holds bin/ProjectGenerator and lib/ (a build dir such as common/bin/CBNINJA_ProjectGenerator, or a
# copy of its bin and lib dirs).
#
# gucef     regenerates this GUCEF checkout with projects/ProjectGenerator_d.ini, with the project info cache off, or on
#           when 'cache' is given.
# consumer  regenerates <dir in it> of <repository> with its generate script (default tools/generate-build-files.sh),
#           with GUCEF_HOME set to a scratch copy of this GUCEF checkout. Both trees are compared.
#
# Every tree is a scratch git worktree of HEAD plus the uncommitted changes and the untracked files, so nothing in the
# checkouts changes. In each one:
#   1. the old generator runs and its output is staged, so that drift of the committed files does not count;
#   2. the old generator runs again: the files that change are the noise list (output that differs between runs);
#   3. the new generator runs: every changed file that is not on the noise list is a difference.
# Exit status 0 means no difference. The worktrees are removed at the end, unless KEEP_WORKTREES=1.
# WORK_DIR (default: a new dir under /tmp) holds the worktrees and the logs.
# HEAD_PATHS (consumer only): paths in <repository> that are taken as in HEAD, without their uncommitted changes.

set -u

if [ $# -lt 3 ]; then
    sed -n '2,25p' "$0"
    exit 2
fi

OLD_PG="$(cd "$1" && pwd)"
NEW_PG="$(cd "$2" && pwd)"
MODE="$3"
shift 3
GUCEF_REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/../../.." && pwd)"
WORK_DIR="${WORK_DIR:-$(mktemp -d /tmp/regen-compare.XXXXXX)}"
mkdir -p "$WORK_DIR"
WORKTREES=()

for pg in "$OLD_PG" "$NEW_PG"; do
    if [ ! -x "$pg/bin/ProjectGenerator" ]; then
        echo "No ProjectGenerator in $pg/bin" >&2
        exit 2
    fi
done

cleanup() {
    if [ "${KEEP_WORKTREES:-0}" != "1" ]; then
        for wt in "${WORKTREES[@]}"; do
            git -C "$wt" worktree remove --force "$wt" >/dev/null 2>&1 || rm -rf "$wt"
        done
    else
        echo "Worktrees kept: ${WORKTREES[*]}"
    fi
}
trap cleanup EXIT

# make_worktree <repository> <dir>: a worktree of HEAD with the uncommitted changes and the untracked files, all staged
make_worktree() {
    local repo="$1" wt="$2"
    git -C "$repo" worktree add -q --detach "$wt" HEAD || return 1
    WORKTREES+=("$wt")
    git -C "$repo" diff --binary HEAD | git -C "$wt" apply --allow-empty || return 1
    (cd "$repo" && git ls-files --others --exclude-standard -z | xargs -0 -r cp --parents -t "$wt/") || return 1
    git -C "$wt" add -A
}

# run_gucef <generator dir> <worktree> <ini> <log>
run_gucef() {
    local pg="$1" wt="$2" ini="$3" log="$4"
    (cd "$wt" && GUCEF_HOME="$wt" GUCEF_CONSOLE_LOGGER=none LD_LIBRARY_PATH="$pg/lib" \
        "$pg/bin/ProjectGenerator" "*ConfigPath=$ini*BootstrapConfigPath=$ini*") > "$log" 2>&1
}

# run_consumer <generator dir> <consumer dir> <script> <gucef worktree> <log>
run_consumer() {
    local pg="$1" dir="$2" script="$3" gwt="$4" log="$5"
    (cd "$dir" && GUCEF_HOME="$gwt" PROJECTGENERATOR_DIR="$pg" "$dir/$script") > "$log" 2>&1
}

# changed_files <worktree>: changed and new files against the index, without generator logs and locks
changed_files() {
    git -C "$1" status --porcelain --untracked-files=all | sed 's/^...//' \
        | grep -v -E '(^|/)(ProjectGenerator_Log\.txt|generate-build-files\.log|\.generate\.lock)$' | sort
}

# step <name> <command...>: runs a generator command and stops on failure
step() {
    local name="$1"
    shift
    echo "  $name"
    if ! "$@"; then
        echo "FAILED: $name, see the logs in $WORK_DIR" >&2
        exit 2
    fi
}

TREES=()
case "$MODE" in
    gucef)
        CACHE="false"
        [ "${1:-}" = "cache" ] && CACHE="true"
        GWT="$WORK_DIR/gucef"
        step "worktree of GUCEF" make_worktree "$GUCEF_REPO" "$GWT"
        INI="$WORK_DIR/pg_d.ini"
        sed "s/\"useProjectInfoCache\"=\"[a-z]*\"/\"useProjectInfoCache\"=\"$CACHE\"/" "$GWT/projects/ProjectGenerator_d.ini" > "$INI"
        RUN_OLD=(run_gucef "$OLD_PG" "$GWT" "$INI")
        RUN_NEW=(run_gucef "$NEW_PG" "$GWT" "$INI")
        TREES=("$GWT")
        ;;
    consumer)
        if [ $# -lt 2 ]; then
            echo "consumer needs <repository> <dir in it>" >&2
            exit 2
        fi
        REPO="$(cd "$1" && pwd)"
        SUB="$2"
        SCRIPT="${3:-tools/generate-build-files.sh}"
        GWT="$WORK_DIR/gucef"
        CWT="$WORK_DIR/consumer"
        step "worktree of GUCEF" make_worktree "$GUCEF_REPO" "$GWT"
        step "worktree of $REPO" make_worktree "$REPO" "$CWT"
        if [ -n "${HEAD_PATHS:-}" ]; then
            # shellcheck disable=SC2086
            step "paths as in HEAD" git -C "$CWT" checkout HEAD -- $HEAD_PATHS
            git -C "$CWT" add -A
        fi
        RUN_OLD=(run_consumer "$OLD_PG" "$CWT/$SUB" "$SCRIPT" "$GWT")
        RUN_NEW=(run_consumer "$NEW_PG" "$CWT/$SUB" "$SCRIPT" "$GWT")
        TREES=("$CWT" "$GWT")
        ;;
    *)
        echo "unknown mode $MODE" >&2
        exit 2
        ;;
esac

echo "Work dir: $WORK_DIR"
step "old generator, first run" "${RUN_OLD[@]}" "$WORK_DIR/old1.log"
for t in "${TREES[@]}"; do git -C "$t" add -A; done
step "old generator, second run" "${RUN_OLD[@]}" "$WORK_DIR/old2.log"
for i in "${!TREES[@]}"; do
    changed_files "${TREES[$i]}" > "$WORK_DIR/noise.$i.txt"
    git -C "${TREES[$i]}" add -A
done
step "new generator" "${RUN_NEW[@]}" "$WORK_DIR/new.log"

STATUS=0
for i in "${!TREES[@]}"; do
    changed_files "${TREES[$i]}" > "$WORK_DIR/changed.$i.txt"
    comm -23 "$WORK_DIR/changed.$i.txt" "$WORK_DIR/noise.$i.txt" > "$WORK_DIR/diff.$i.txt"
    echo "${TREES[$i]}: $(wc -l < "$WORK_DIR/noise.$i.txt") noise, $(wc -l < "$WORK_DIR/diff.$i.txt") different"
    if [ -s "$WORK_DIR/diff.$i.txt" ]; then
        STATUS=1
        head -20 "$WORK_DIR/diff.$i.txt"
        git -C "${TREES[$i]}" diff --stat | tail -1
        git -C "${TREES[$i]}" diff > "$WORK_DIR/diff.$i.patch"
    fi
done
[ $STATUS -eq 0 ] && echo "No difference"
exit $STATUS
