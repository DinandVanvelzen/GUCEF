#!/bin/sh
# fetch.sh URL SHA256 TARGET: downloads a file and checks it. An interrupted download is kept next to the target and
# continued the next time; one that turns out wrong is removed and fetched again from the start once.
set -eu
url="$1"
sha256="$2"
target="$3"
partial="${target}.partial"

correct() { echo "${sha256}  $1" | sha256sum -c - >/dev/null 2>&1; }
download() { curl -fL --retry 10 --retry-delay 5 --connect-timeout 30 --speed-limit 1000 --speed-time 120 -sS "$@" -o "${partial}" "${url}"; }

if [ -f "${target}" ] && correct "${target}"; then
    exit 0
fi
# keeps what has arrived and gives up: the next run goes on from there
interrupted() { echo "ERROR: the download of ${url} stopped; run again to continue it." >&2; exit 1; }
if ! { [ -f "${partial}" ] && correct "${partial}"; }; then
    if [ -f "${partial}" ]; then
        status=0
        download -C - || status=$?
        # 22 and 33: the server cannot continue from there (the file is complete or changed): handled below
        case "${status}" in 0|22|33) ;; *) interrupted ;; esac
    else
        download || interrupted
    fi
    if ! correct "${partial}"; then
        echo "The file from ${url} does not have the expected SHA-256; fetching it again from the start." >&2
        rm -f "${partial}"
        download || interrupted
        correct "${partial}" || { rm -f "${partial}"; echo "ERROR: ${url} does not have the expected SHA-256." >&2; exit 1; }
    fi
fi
mv "${partial}" "${target}"
