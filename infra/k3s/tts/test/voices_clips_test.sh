#!/bin/bash
# Which files of a folder voices.sh learns a voice from. Needs python3 and tar. Exit code 0 when every case passes.
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
WORK="$(mktemp -d)"
trap 'rm -rf -- "${WORK:?}"' EXIT
FAILED=0
clip() { python3 -I -c "import sys,wave;w=wave.open(sys.argv[1],'wb');w.setnchannels(1);w.setsampwidth(2);w.setframerate(int(sys.argv[2]));w.writeframes(b'\0\0'*int(sys.argv[2]));w.close()" "$1" "$2"; }
# rate_of FOLDER: the sample rate of the recording voices.sh makes of it, with no voice service to hand it to
rate_of() {
    rm -rf -- "${WORK:?}/recordings"
    PATH="${WORK}/bin:${PATH}" TTS_RECORDINGS_DIR="${WORK}/recordings" "${SCRIPT_DIR}/voices.sh" add "$1" test >/dev/null 2>&1
    python3 -I -c "import sys,wave;print(wave.open(sys.argv[1]).getframerate())" "${WORK}/recordings/test.wav" 2>/dev/null
}
mkdir -p "${WORK}/bin" "${WORK}/loose/sub" "${WORK}/packed/samples" "${WORK}/nested/a" "${WORK}/in"
printf '#!/bin/bash\nexit 1\n' > "${WORK}/bin/kubectl"; cp "${WORK}/bin/kubectl" "${WORK}/bin/docker"; chmod +x "${WORK}/bin/"*
clip "${WORK}/loose/1.wav" 22050; clip "${WORK}/loose/sub/2.wav" 44100
clip "${WORK}/in/1.wav" 16000; tar -C "${WORK}/in" -cf "${WORK}/packed/set.tar" 1.wav; clip "${WORK}/packed/samples/s.wav" 44100
clip "${WORK}/nested/a/1.wav" 8000
check() { if [ "$(rate_of "${WORK}/$2")" = "$3" ]; then echo "PASS $1"; else echo "FAIL $1"; FAILED=1; fi; }
check "clips of the folder before those of subfolders" loose 22050
check "archives of the folder before clips of subfolders" packed 16000
check "clips in subfolders when there is nothing else" nested 8000
exit ${FAILED}
