#!/bin/sh
# Init container: the Python packages of requirements.txt on the volume (once per version of the file) and the model.
set -e
STAMP=$(python3 -c "import hashlib,sys;print(hashlib.sha256(open('/app/requirements.txt','rb').read()).hexdigest())")
if [ "$(cat /data/site-packages/.stamp 2>/dev/null)" != "${STAMP}" ]; then
    rm -rf /data/site-packages
    pip install --no-cache-dir --disable-pip-version-check --target /data/site-packages -r /app/requirements.txt
    echo "${STAMP}" > /data/site-packages/.stamp
fi
exec python3 /app/fetch.py
