#!/bin/bash
# What the package scripts (ci_deb.sh, ci_conan.sh) share: reading secrets and running the tests that gate a publication.
# Sourced, not executed.

# ci_read_secret <value> <file>: the value, or when it is empty the first line of the file when that is readable
ci_read_secret()
{
    local value="$1"
    if [ -z "${value}" ] && [ -n "${2:-}" ] && [ -r "$2" ]; then
        value="$(tr -d '\r\n' < "$2")"
    fi
    printf '%s' "${value}"
}

# ci_package_tests <modules about to be published, comma separated> <cell id>: builds and runs the tests of what is
# about to be published and of what depends on it (ci_cell.sh, RelWithDebInfo as the packages are), and says which
# modules a failed test holds back. Uses REPO_ROOT, PLAN_ARGS (the arguments of ci_package_plan.py), BUILD_ROOT,
# REPORT_ROOT and LAUNCHER of the caller. Sets GATE to one line per held back module: module, the failed tests (tab
# separated). Returns 0, 2 when the tests could not be determined, 3 when their results could not be evaluated
ci_package_tests()
{
    local publish_list="$1" cell="$2" planner tests test_targets
    planner="$(dirname "${BASH_SOURCE[0]}")/ci_package_plan.py"
    GATE=""
    tests="$(python3 -I "${planner}" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}" --tests --publish "${publish_list}")" || return 2
    if [ -z "${tests}" ]; then
        echo "No tests cover what is about to be published"
        return 0
    fi
    test_targets="$(echo "${tests}" | cut -f1 | tr '\n' ' ')"
    echo "Tests before publishing: ${test_targets}"
    # the test code gets none of the tokens
    env GITHUB_WORKSPACE="${REPO_ROOT}" CI_REPORT_UPLOAD_URL= CELL_ID="${cell}" CELL_MODE=test CELL_PLATFORM=linux64 \
        CELL_COMPILER=gcc CELL_CPP_STANDARD= CELL_BUILD_TYPE=RelWithDebInfo CELL_PRODUCTS="${test_targets}" \
        CELL_BUILD_ROOT="${BUILD_ROOT}/tests" CELL_CLEAN_BUILDS=1 CELL_REPORT_DIR="${REPORT_ROOT}" \
        CELL_CMAKE_ARGS="-DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5 ${LAUNCHER[*]}" \
        bash "$(dirname "${BASH_SOURCE[0]}")/ci_cell.sh"
    GATE="$(python3 -I "${planner}" --repo "${REPO_ROOT}" "${PLAN_ARGS[@]}" --gate "${REPORT_ROOT}/${cell}/report.json" --publish "${publish_list}")" \
        || return 3
}
