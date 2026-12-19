#!/bin/bash
# Test of runner/macos/setup.sh without a Mac: the macOS commands, the bootstrap of the build tools and forgejo-runner are
# stand-ins, the home directory is a scratch directory. Checks that the runner's work directory has no blank in its path
# (forgejo-runner cannot start a step below one), that a directory with a blank is refused, that the runner next to the script
# (the one of the installation medium) is taken, and that a runner which is built is signed with its fixed identifier.
#
# Usage: runner/macos/test_setup.sh      (TMPDIR: where the scratch directory goes)

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
SCRATCH="$(mktemp -d "${TMPDIR:-/tmp}/gucef-runner-test.XXXXXX")" || exit 1
trap 'rm -rf "${SCRATCH}"' EXIT
FAILED=0

check()
{
    if [ "$2" = "0" ]; then echo "ok: $1"; else echo "FAILED: $1" >&2; FAILED=1; fi
}
stub()
{
    printf '#!/bin/sh\n%s\n' "$2" > "${SCRATCH}/bin/$1"
    chmod +x "${SCRATCH}/bin/$1"
}

mkdir -p "${SCRATCH}/bin" "${SCRATCH}/given" "${SCRATCH}/infra/runner/macos" "${SCRATCH}/home"
cp "${SCRIPT_DIR}/setup.sh" "${SCRATCH}/infra/runner/macos/setup.sh"
printf '#!/bin/sh\nexit 0\n' > "${SCRATCH}/infra/runner/macos/bootstrap-tools.sh"
chmod +x "${SCRATCH}/infra/runner/macos/bootstrap-tools.sh"
stub uname 'echo Darwin'
stub id 'echo 501'
stub scutil 'echo testmac'
stub launchctl 'exit 1'
for tool in clang make git python3; do stub "${tool}" 'exit 0'; done
RUNNER_STUB='case "$1" in register) echo "{}" > .runner ;; --version) echo "forgejo-runner version dev" ;; esac'
printf '#!/bin/sh\n%s\n' "${RUNNER_STUB}" > "${SCRATCH}/given/forgejo-runner"
chmod +x "${SCRATCH}/given/forgejo-runner"
stub go "mkdir -p \"\${GOBIN}\" && cp '${SCRATCH}/given/forgejo-runner' \"\${GOBIN}/runner\""
stub codesign "case \"\$1\" in -dv) exit 1 ;; *) echo \"\$*\" >> '${SCRATCH}/codesign.log' ;; esac"

# run_setup HOME RUNNER_DIR [arguments of setup.sh]
run_setup()
{
    local home="$1" dir="$2"
    shift 2
    env -i PATH="${SCRATCH}/bin:/usr/bin:/bin" HOME="${home}" FORGEJO_URL=http://forgejo.invalid:32001 FORGEJO_RUNNER_TOKEN=test \
        ${dir:+FORGEJO_RUNNER_MACOS_DIR="${dir}"} bash "${SCRATCH}/infra/runner/macos/setup.sh" --no-start "$@"
}

run_setup "${SCRATCH}/home" "" --binary "${SCRATCH}/given/forgejo-runner" > "${SCRATCH}/default.log" 2>&1
check "setup succeeds with the default directory" $?
WORKDIR="$(sed -n 's/^ *workdir_parent: //p' "${SCRATCH}/home/Library/gucef-forgejo-runner/config.yml" 2>/dev/null)"
[ "${WORKDIR}" = "${SCRATCH}/home/Library/gucef-forgejo-runner/work" ]
check "the work directory is ~/Library/gucef-forgejo-runner/work" $?
case "${WORKDIR}" in *[[:space:]]*|"") false ;; *) true ;; esac
check "the work directory has no blank in its path" $?

run_setup "${SCRATCH}/home" "${SCRATCH}/with blank" --binary "${SCRATCH}/given/forgejo-runner" > "${SCRATCH}/blank.log" 2>&1
[ $? -ne 0 ] && grep -q 'has a blank in its path' "${SCRATCH}/blank.log" && [ ! -e "${SCRATCH}/with blank" ]
check "a runner directory with a blank is refused and not made" $?

run_setup "${SCRATCH}/home" "${SCRATCH}/built" > "${SCRATCH}/built.log" 2>&1
check "setup builds a runner when there is none" $?
grep -q -- "--identifier org.gucef.forgejo-runner ${SCRATCH}/built/bin/forgejo-runner" "${SCRATCH}/codesign.log" 2>/dev/null
check "the built runner is signed with its fixed identifier" $?

cp "${SCRATCH}/given/forgejo-runner" "${SCRATCH}/infra/runner/macos/forgejo-runner"
echo 13.2.1 > "${SCRATCH}/infra/runner/macos/forgejo-runner.version"
run_setup "${SCRATCH}/home" "${SCRATCH}/medium" > "${SCRATCH}/medium.log" 2>&1
[ $? -eq 0 ] && [ ! -e "${SCRATCH}/medium/bin/forgejo-runner" ] && grep -q "Runner executable: ${SCRATCH}/infra/runner/macos/forgejo-runner " "${SCRATCH}/medium.log"
check "the runner next to the script is taken and nothing is built" $?

[ "${FAILED}" = "0" ] || { cat "${SCRATCH}"/*.log >&2; exit 1; }
