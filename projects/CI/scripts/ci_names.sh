#!/bin/bash
# What the CI scripts share: the names ci_deb.sh gives the packages it makes and ci_image.sh looks them up by, and the
# upload of job reports. Sourced, not executed.

# Maps that also work with the bash 3.2 of macOS, which has no 'declare -A': the value of a key is in a variable of its
# own. The keys are module and package names, in which '_', '-' and '.' are told apart.
# ci_map_var <map> <key>: sets CI_MAP_VAR to the variable of the entry
ci_map_var()
{
    CI_MAP_VAR="${2//_/_u}"
    CI_MAP_VAR="${CI_MAP_VAR//-/_d}"
    CI_MAP_VAR="${CI_MAP_VAR//./_p}"
    CI_MAP_VAR="CIMAP_$1_${CI_MAP_VAR//[^A-Za-z0-9_]/_x}"
}

# ci_map_set <map> <key> <value>
ci_map_set()
{
    ci_map_var "$1" "$2"
    printf -v "${CI_MAP_VAR}" '%s' "$3"
}

# ci_map_get <map> <key>: prints the value, nothing when the map has no such entry
ci_map_get()
{
    ci_map_var "$1" "$2"
    printf '%s' "${!CI_MAP_VAR:-}"
}

# ci_scratch_ref <ref>: true unless the ref is one of the published branches (CI_PUSH_BRANCHES, default master,main)
ci_scratch_ref()
{
    local branch published
    IFS=',' read -r -a published <<< "${CI_PUSH_BRANCHES:-master,main}"
    for branch in "${published[@]}"; do
        branch="$(echo "${branch}" | tr -d '[:space:]')"
        [ -n "${branch}" ] && [ "$1" = "refs/heads/${branch}" ] && return 1
    done
    return 0
}

# The naming of the project that is built. A project that depends on other projects (Project.xml <ProjectDependencies>)
# sets its own:
#   CI_TARGET_PREFIX          prefix of its executable targets (default GUCEF_exe_)
#   CI_PACKAGE_PREFIX         prefix of its package names (default gucef-)
#   CI_PACKAGE_KEEP_PREFIXES  comma separated name prefixes that are kept without the package prefix (default gucef,gup)
#   CI_VENDOR                 name in the package descriptions and the maintainer field (default GUCEF)
# The modules of the projects it depends on keep the names their own project gives them: ci_load_foreign_modules.
export CI_TARGET_PREFIX="${CI_TARGET_PREFIX:-GUCEF_exe_}"
CI_VENDOR="${CI_VENDOR:-GUCEF}"
CI_FOREIGN_LIST=""

# ci_is_foreign_module <module>: true for a module of a project this one depends on
ci_is_foreign_module()
{
    [ -n "$(ci_map_get FOREIGN "$1")" ]
}

# ci_name_with_prefix <name> <package prefix> <kept prefixes, comma separated>
ci_name_with_prefix()
{
    local name="$1" lower_name keep lower_keep
    lower_name="$(echo "${name}" | tr 'A-Z' 'a-z')"
    for keep in $(echo "$3" | tr ',' ' '); do
        lower_keep="$(echo "${keep}" | tr 'A-Z' 'a-z')"
        case "${lower_name}" in "${lower_keep}"*) echo "${name}"; return ;; esac
    done
    echo "$2${name}"
}

# ci_package_name <exe target or module>: lowercase, '_' -> '-' (for Debian and container images). GUCEF_exe_gucefChatHub
# gives gucefchathub, GUCEF_exe_AssetStoreService gucef-assetstoreservice, the module gucefCORE gucefcore,
# dstorepluginJSONPARSER gucef-dstorepluginjsonparser. A module of a project this one depends on gets the GUCEF naming
ci_package_name()
{
    local name
    if ci_is_foreign_module "$1"; then
        ci_name_with_prefix "$(echo "$1" | tr 'A-Z_' 'a-z-')" "gucef-" "gucef,gup"
        return
    fi
    name="$(echo "${1#"${CI_TARGET_PREFIX}"}" | tr 'A-Z_' 'a-z-')"
    ci_name_with_prefix "${name}" "${CI_PACKAGE_PREFIX:-gucef-}" "${CI_PACKAGE_KEEP_PREFIXES:-gucef,gup}"
}

# ci_cased_package_name <exe target or module>: preserves casing and '_' (for NuGet, RPM, Cargo and Android generic
# packages). gucefVFS gives gucefVFS, GucefLogService GucefLogService, GUPPatchingService GUPPatchingService,
# dstorepluginJSONPARSER gucef-dstorepluginJSONPARSER, OgreCodec_Assimp gucef-OgreCodec_Assimp,
# GUCEF_exe_AssetStoreService gucef-AssetStoreService. A module of a project this one depends on gets the GUCEF naming
ci_cased_package_name()
{
    local name
    if ci_is_foreign_module "$1"; then
        ci_name_with_prefix "$1" "gucef-" "gucef,gup"
        return
    fi
    name="${1#"${CI_TARGET_PREFIX}"}"
    ci_name_with_prefix "${name}" "${CI_PACKAGE_PREFIX:-gucef-}" "${CI_PACKAGE_KEEP_PREFIXES:-gucef,gup}"
}

# ci_load_foreign_modules <project root> <ci_package_plan.py>: fills CI_FOREIGN_LIST with the modules of the projects
# the project depends on, the map FOREIGN with them, and the map FOREIGN_INTERFACE with the interface of each, as the
# packages of those projects provide it. Nothing for a project without dependency projects
ci_load_foreign_modules()
{
    local module interface lines
    lines="$(python3 -I "$2" --repo "$1" --foreign)" || return 1
    while IFS=$'\t' read -r module interface; do
        [ -n "${module}" ] || continue
        CI_FOREIGN_LIST="${CI_FOREIGN_LIST:+${CI_FOREIGN_LIST} }${module}"
        ci_map_set FOREIGN "${module}" 1
        [ -n "${interface}" ] && ci_map_set FOREIGN_INTERFACE "${module}" "${interface}"
    done <<< "${lines}"
    return 0
}

# ci_package_version <ref> <run id> <commit>: the version of a run; that of a scratch run, which every package of it
# has, sorts before every published one (published packages are versioned by ci_package_plan.py)
ci_package_version()
{
    local run commit
    run="$(echo "$2" | tr -cd '0-9')"
    commit="$(echo "$3" | tr -cd '0-9a-f' | cut -c1-12)"
    if ci_scratch_ref "$1"; then
        echo "0.0.0~scratch${run:-0}.g${commit:-unknown}"
    else
        echo "0.1.0+${run:-0}.g${commit:-unknown}"
    fi
}

# ci_upload_generic <label> <base url> <token> <package> <version> <scratch dir> <file>...: PUT to the Forgejo generic
# package registry, <base>/<package>/<version>/<file name>; a file of an earlier attempt of the run is replaced. The token
# is never printed. Returns 0 when every file is uploaded or the upload is skipped (no URL or token), 1 when a file failed
ci_upload_generic()
{
    local label="$1" base="$2" token="$3" package="$4" version="$5" header="$6/upload-header" file name code uploaded=0 failures=0 url
    shift 6
    if [ -z "${base}" ] || [ -z "${token}" ]; then
        echo "${label}: skipped (no upload URL or token)"
        return 0
    fi
    command -v curl >/dev/null || { echo "WARNING: ${label} skipped, curl is missing"; return 0; }
    url="${base%/}/${package}/${version}"
    ( umask 077 && printf 'Authorization: token %s\n' "${token}" > "${header}" )
    for file in "$@"; do
        [ -f "${file}" ] || continue
        name="$(basename "${file}")"
        code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 600 -H @"${header}" -X PUT --upload-file "${file}" "${url}/${name}")"
        if [ "${code}" = "409" ]; then
            curl -s -o /dev/null --max-time 60 -H @"${header}" -X DELETE "${url}/${name}"
            code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 600 -H @"${header}" -X PUT --upload-file "${file}" "${url}/${name}")"
        fi
        case "${code}" in
            200|201) uploaded=$((uploaded + 1)) ;;
            *) failures=$((failures + 1)); echo "WARNING: ${label} of ${name} failed (HTTP ${code})" ;;
        esac
    done
    rm -f "${header}"
    echo "${label}: ${uploaded} file(s) to ${url}, ${failures} failed"
    [ "${failures}" -eq 0 ]
}

# ci_upload_report <base url> <token> <version> <scratch dir> <file>...: ci_upload_generic into the package ci-reports;
# failures are warnings
ci_upload_report()
{
    local base="$1" token="$2" version="$3" scratch="$4"
    shift 4
    ci_upload_generic "Report upload" "${base}" "${token}" ci-reports "${version}" "${scratch}" "$@" || true
    return 0
}

# ci_env_value <service file> <key>: KEY=value, one pair of surrounding quotes removed
ci_env_value()
{
    sed -n "s/^$2=//p" "$1" | tail -n 1 | tr -d '\r' | sed -e 's/^"\(.*\)"$/\1/' -e "s/^'\(.*\)'$/\1/"
}

# ci_fetch_packages <repository root> [platform]: gets the binary packages the repository pins (dependencies/external)
# when a package is meant for the platform (the platform of a cell, such as android64; empty: every package). The
# packages are built against by the generated build files, and they are not in git. Needs the network
ci_fetch_packages()
{
    local root="$1" platform="${2:-}" modules="$1/dependencies/external/ModuleInfo.xml" wanted=false entry
    local fetcher="${root}/projects/CI/scripts/gucef_packages.sh"
    [ -f "${root}/dependencies/external/Packages.lock.xml" ] && [ -f "${fetcher}" ] && [ -f "${modules}" ] || return 0
    for entry in $(sed -n 's/.*Type="BinaryPackage" Platform="\([^"]*\)".*/\1/p' "${modules}" | tr ';' ' ' | tr 'A-Z' 'a-z'); do
        [ "${entry}" = "mswin" ] && entry="win"
        if [ -z "${platform}" ] || [ "${entry}" = "all" ] || [ "${platform#"${entry}"}" != "${platform}" ]; then
            wanted=true
        fi
    done
    ${wanted} || return 0
    echo "Packages for ${platform:-all platforms}: gucef_packages.sh fetch"
    GUCEF_HOME="${root}" GUCEF_PACKAGE_PLATFORMS="${platform}" bash "${fetcher}" fetch
}
