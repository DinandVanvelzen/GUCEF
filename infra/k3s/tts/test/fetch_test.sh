#!/bin/bash
# Tests of ../container/fetch.sh (resumed, damaged and wrong downloads) against a web server in a docker container.
# Needs docker. Exit code 0 when every case passes.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
IMAGE="${IMAGE:-$(. "${SCRIPT_DIR}/../../voice/lib.sh"; echo "${VOICE_IMAGE_WEB}")}"

docker run --rm -v "${SCRIPT_DIR}/../container/fetch.sh:/fetch.sh:ro" "${IMAGE}" sh -c '
    rm -f /var/log/nginx/access.log
    nginx >/dev/null 2>&1
    cd /usr/share/nginx/html && head -c 3000000 /dev/urandom > file
    sum=$(sha256sum file | cut -d" " -f1)
    url=http://127.0.0.1/file
    failed=0
    check() { if eval "$2"; then echo "PASS $1"; else echo "FAIL $1"; failed=1; fi; }
    sh /fetch.sh $url $sum /tmp/a >/dev/null 2>&1
    check "a download" "cmp -s file /tmp/a"
    head -c 1000000 file > /tmp/b.partial
    sh /fetch.sh $url $sum /tmp/b >/dev/null 2>&1
    check "an interrupted download is continued" "cmp -s file /tmp/b && grep -q \" 206 2000000 \" /var/log/nginx/access.log"
    head -c 1000000 /dev/urandom > /tmp/c.partial
    sh /fetch.sh $url $sum /tmp/c >/dev/null 2>&1
    check "a damaged partial file is fetched again" "cmp -s file /tmp/c"
    cp file /tmp/d.partial
    sh /fetch.sh $url $sum /tmp/d >/dev/null 2>&1
    check "a complete partial file is taken" "cmp -s file /tmp/d"
    head -c 4000000 /dev/urandom > /tmp/e.partial
    sh /fetch.sh $url $sum /tmp/e >/dev/null 2>&1
    check "a partial file that is too long is fetched again" "cmp -s file /tmp/e"
    sh /fetch.sh $url 0000000000000000000000000000000000000000000000000000000000000000 /tmp/f >/dev/null 2>&1
    check "a wrong checksum fails and leaves nothing" "[ ! -e /tmp/f ] && [ ! -e /tmp/f.partial ]"
    head -c 1000000 file > /tmp/g.partial
    sh /fetch.sh http://127.0.0.1:9/file $sum /tmp/g >/dev/null 2>&1
    check "an unreachable server keeps the partial file" "[ -s /tmp/g.partial ] && [ ! -e /tmp/g ]"
    exit $failed
'
