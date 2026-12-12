#!/usr/bin/env python3
"""Downloads the model VOICEPRINT_MODEL_ID names in models.list into VOICEPRINT_MODEL_DIR, unless a file with the right sha256 is
there. A download whose sha256 differs is deleted and the exit code is 1."""
import hashlib
import os
import sys
import urllib.request


def sha256_of(path):
    digest = hashlib.sha256()
    with open(path, 'rb') as handle:
        for block in iter(lambda: handle.read(1 << 20), b''):
            digest.update(block)
    return digest.hexdigest()


def main():
    wanted = os.environ.get('VOICEPRINT_MODEL_ID', 'wespeaker-voxceleb-resnet34')
    directory = os.environ.get('VOICEPRINT_MODEL_DIR', '/data/models')
    listing = os.environ.get('VOICEPRINT_MODELS_LIST', '/app/models.list')
    os.makedirs(directory, exist_ok=True)
    with open(listing) as handle:
        for line in handle:
            if line.startswith('#') or not line.strip():
                continue
            model_id, name, checksum, url = line.rstrip('\n').split('\t')
            if model_id != wanted:
                continue
            target = os.path.join(directory, name)
            if os.path.exists(target) and sha256_of(target) == checksum:
                print('model %s is on the volume' % model_id)
                return 0
            print('downloading model %s' % model_id)
            part = target + '.part'
            with urllib.request.urlopen(url, timeout=300) as source, open(part, 'wb') as out:
                while True:
                    block = source.read(1 << 20)
                    if not block:
                        break
                    out.write(block)
            if sha256_of(part) != checksum:
                os.remove(part)
                print('the sha256 of the download of %s is not the one in models.list' % model_id, file=sys.stderr)
                return 1
            os.replace(part, target)
            return 0
    print('model %s is not in models.list' % wanted, file=sys.stderr)
    return 1


if __name__ == '__main__':
    sys.exit(main())
