#!/bin/bash
# Makes conan and conan_server available without root. Sourced, not executed.
#
# ensure_conan <venv dir>: succeeds when 'conan' and 'conan_server' are on the path or in the venv. Otherwise it makes the
# venv with python3, gets pip when the python has none (the wheel of pypi.org, checked against the sha256 pypi.org
# publishes), installs the packages conan and conan-server into it and puts its bin dir on the path. Needs network access
# to pypi.org only when something has to be installed. Returns 1 when it could not be done, with the reason on stderr.
ensure_conan()
{
    local venv="$1" url digest wheel
    if command -v conan >/dev/null 2>&1 && command -v conan_server >/dev/null 2>&1; then
        return 0
    fi
    if [ -x "${venv}/bin/conan" ] && [ -x "${venv}/bin/conan_server" ]; then
        export PATH="${venv}/bin:${PATH}"
        return 0
    fi
    command -v python3 >/dev/null 2>&1 || { echo "ensure_conan: python3 is not installed" >&2; return 1; }
    rm -rf "${venv}"
    if ! { python3 -m venv "${venv}" >/dev/null 2>&1 && "${venv}/bin/python" -m pip --version >/dev/null 2>&1; }; then
        # a python without ensurepip: a venv without pip, and the pip wheel of pypi.org to run pip from
        rm -rf "${venv}"
        python3 -m venv --without-pip "${venv}" >&2 || { echo "ensure_conan: python3 -m venv failed" >&2; return 1; }
        command -v curl >/dev/null 2>&1 || { echo "ensure_conan: curl is needed to get pip" >&2; return 1; }
        local meta
        meta="$(curl -fsS --max-time 60 https://pypi.org/pypi/pip/json)" || { echo "ensure_conan: pypi.org is not reachable" >&2; return 1; }
        read -r url digest <<< "$(printf '%s' "${meta}" | python3 -I -c '
import json, sys
files = [u for u in json.load(sys.stdin)["urls"] if u["filename"].endswith("-py3-none-any.whl")]
print(files[0]["url"], files[0]["digests"]["sha256"])')"
        [ -n "${url}" ] && [ -n "${digest}" ] || { echo "ensure_conan: no pip wheel found at pypi.org" >&2; return 1; }
        wheel="${venv}/pip-bootstrap.whl"
        curl -fsSL --max-time 300 -o "${wheel}" "${url}" || { echo "ensure_conan: download of pip failed" >&2; return 1; }
        [ "$(sha256sum "${wheel}" | cut -d' ' -f1)" = "${digest}" ] || { echo "ensure_conan: the pip wheel does not match its checksum" >&2; return 1; }
        "${venv}/bin/python" "${wheel}/pip" install -q 'conan>=2.0,<3' 'conan-server>=2.0,<3' >&2 || { echo "ensure_conan: pip install of conan failed" >&2; return 1; }
    else
        "${venv}/bin/python" -m pip install -q 'conan>=2.0,<3' 'conan-server>=2.0,<3' >&2 || { echo "ensure_conan: pip install of conan failed" >&2; return 1; }
    fi
    [ -x "${venv}/bin/conan" ] && [ -x "${venv}/bin/conan_server" ] || { echo "ensure_conan: conan or conan_server is missing after the install" >&2; return 1; }
    export PATH="${venv}/bin:${PATH}"
}
