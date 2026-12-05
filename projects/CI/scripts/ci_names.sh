#!/bin/bash
# What the CI scripts share: the names ci_deb.sh gives the packages it makes and ci_image.sh looks them up by, and the
# upload of job reports. Sourced, not executed.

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

# ci_package_name <exe target or module>: GUCEF_exe_gucefChatHub gives gucefchathub, GUCEF_exe_AssetStoreService
# gucef-assetstoreservice, the module gucefCORE gucefcore, dstorepluginJSONPARSER gucef-dstorepluginjsonparser
ci_package_name()
{
    local name
    name="$(echo "${1#GUCEF_exe_}" | tr 'A-Z_' 'a-z-')"
    case "${name}" in
        gucef*|gup*) echo "${name}" ;;
        *) echo "gucef-${name}" ;;
    esac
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

# ci_upload_report <base url> <token> <version> <scratch dir> <file>...: PUT to the Forgejo generic package registry,
# package ci-reports; a file of an earlier attempt of the run is replaced. The token is never printed; failures are
# warnings
ci_upload_report()
{
    local base="$1" token="$2" version="$3" header="$4/upload-header" file name code uploaded=0 failures=0 url
    shift 4
    if [ -z "${base}" ] || [ -z "${token}" ]; then
        echo "Report upload: skipped (CI_REPORT_UPLOAD_URL or CI_REPORT_TOKEN not set)"
        return 0
    fi
    command -v curl >/dev/null || { echo "WARNING: report upload skipped, curl is missing"; return 0; }
    url="${base%/}/ci-reports/${version}"
    ( umask 077 && printf 'Authorization: token %s\n' "${token}" > "${header}" )
    for file in "$@"; do
        [ -f "${file}" ] || continue
        name="$(basename "${file}")"
        code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${header}" -X PUT --upload-file "${file}" "${url}/${name}")"
        if [ "${code}" = "409" ]; then
            curl -s -o /dev/null --max-time 60 -H @"${header}" -X DELETE "${url}/${name}"
            code="$(curl -s -o /dev/null -w '%{http_code}' --max-time 120 -H @"${header}" -X PUT --upload-file "${file}" "${url}/${name}")"
        fi
        case "${code}" in
            200|201) uploaded=$((uploaded + 1)) ;;
            *) failures=$((failures + 1)); echo "WARNING: report upload of ${name} failed (HTTP ${code})" ;;
        esac
    done
    rm -f "${header}"
    echo "Report upload: ${uploaded} file(s) to ${url}, ${failures} failed"
}

# ci_env_value <service file> <key>: KEY=value, one pair of surrounding quotes removed
ci_env_value()
{
    sed -n "s/^$2=//p" "$1" | tail -n 1 | tr -d '\r' | sed -e 's/^"\(.*\)"$/\1/' -e "s/^'\(.*\)'$/\1/"
}
