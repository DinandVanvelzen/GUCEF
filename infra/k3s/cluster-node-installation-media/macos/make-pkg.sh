#!/bin/bash
# Makes the installer package (.pkg) of a Mac from the medium of make-media.sh: the macOS counterpart of the NSIS installer of
# Windows (infra/k3s/lablink/windows-installer). DRAFT: not run on a Mac yet.
#
# The installer has a page with the components to choose from:
#   * the lab link and the MCP services (always)
#   * the Forgejo build runner (default on)         -> install.sh --with-runner
#   * the Linux node, a k3s node in a Linux virtual machine of the Mac (default off)  -> install.sh --with-linux-node
# It puts the medium in /usr/local/share/gucef-lab-installer and, as its last step, runs install.sh of the medium for the user
# that is logged in at the Mac (launchd agents belong to a user, an installer package runs as root). The lab secret of the
# medium (lab-secret) is used when the medium has one, else the machine waits for approval on the hub. The log of the
# installation is /var/log/gucef-lab-installer.log.
#
# Usage: macos/make-pkg.sh [--medium DIR] [--output DIR] [--version V] [--dry-run]
#   --medium DIR   the medium made by make-media.sh, default <repository>/common/bin/cluster-node-installation-media/gucef-lab-macos
#   --output DIR   where gucefLab-<version>-<arch>.pkg goes, default the directory that holds the medium
#   --dry-run      only write the working directory (the root of every component, the scripts and distribution.xml) and say where
#                  it is; no package tools are called, so this also runs where they are not (Linux)
# Signing and notarizing, from the environment; what is blank is not done and the package is unsigned (it opens through
# right click, Open; Gatekeeper warns):
#   GUCEF_MACOS_INSTALLER_SIGN_IDENTITY   a "Developer ID Installer" identity: productbuild signs the package with it
#   GUCEF_MACOS_NOTARY_PROFILE            a notarytool keychain profile (xcrun notarytool store-credentials): the signed package
#                                         is notarized and stapled; needs the installer identity
# The programs on the medium are signed by make-media.sh, with GUCEF_MACOS_CODESIGN_IDENTITY ("Developer ID Application").

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
GUCEF_ROOT="$(cd "${SCRIPT_DIR}/../../../.." && pwd)"
INSTALL_LOCATION="/usr/local/share/gucef-lab-installer"
PKG_ID="org.gucef.lab"

fail()
{
    echo "ERROR: $1" >&2
    [ -n "$2" ] && echo "       $2" >&2
    exit 1
}

MEDIUM=""; OUTPUT=""; VERSION=""; DRY_RUN=false
while [ $# -gt 0 ]; do
    case "$1" in
        --medium) [ $# -ge 2 ] || fail "--medium needs a directory"; MEDIUM="$2"; shift ;;
        --output) [ $# -ge 2 ] || fail "--output needs a directory"; OUTPUT="$2"; shift ;;
        --version) [ $# -ge 2 ] || fail "--version needs a version"; VERSION="$2"; shift ;;
        --dry-run) DRY_RUN=true ;;
        -h|--help) sed -n '2,/^# The programs on the medium/p' "${BASH_SOURCE[0]}" | sed 's/^# \{0,1\}//'; exit 0 ;;
        *) fail "unknown argument: $1" ;;
    esac
    shift
done
[ -n "${MEDIUM}" ] || MEDIUM="${GUCEF_ROOT}/common/bin/cluster-node-installation-media/gucef-lab-macos"
MEDIUM="$(cd "${MEDIUM}" 2>/dev/null && pwd)" || fail "the medium ${MEDIUM} is not there" "Make it first: macos/make-media.sh [--bundle-runner]"
for f in install.sh uninstall.sh VERSION SHA256SUMS README.txt; do
    [ -f "${MEDIUM}/${f}" ] || fail "${MEDIUM} is not a medium of make-media.sh: ${f} is missing"
done
[ -n "${VERSION}" ] || VERSION="$(tr -d '\r\n ' < "${MEDIUM}/VERSION")"
printf '%s' "${VERSION}" | grep -Eq '^[0-9]+(\.[0-9]+)*$' || fail "the version ${VERSION} is not a dotted number" "An installer package version is numbers and dots."
ARCH="$(ls "${MEDIUM}/payload" 2>/dev/null | head -n 1)"
case "${ARCH}" in arm64|x86_64) ;; *) fail "the medium holds no programs of arm64 or x86_64 (payload/${ARCH})" ;; esac
[ -n "${OUTPUT}" ] || OUTPUT="$(dirname "${MEDIUM}")"
mkdir -p "${OUTPUT}" && OUTPUT="$(cd "${OUTPUT}" && pwd)" || fail "cannot create ${OUTPUT}"

SIGN_ID="${GUCEF_MACOS_INSTALLER_SIGN_IDENTITY}"
NOTARY_PROFILE="${GUCEF_MACOS_NOTARY_PROFILE}"
if [ -n "${NOTARY_PROFILE}" ] && [ -z "${SIGN_ID}" ]; then
    fail "GUCEF_MACOS_NOTARY_PROFILE is set and GUCEF_MACOS_INSTALLER_SIGN_IDENTITY is not" "Only a signed package can be notarized."
fi
if ! ${DRY_RUN}; then
    [ "$(uname -s)" = "Darwin" ] || fail "pkgbuild and productbuild run on macOS" "--dry-run writes the working directory anywhere."
    for tool in pkgbuild productbuild; do
        command -v "${tool}" >/dev/null 2>&1 || fail "${tool} is missing" "Install the Xcode command line tools: xcode-select --install"
    done
fi
[ -n "${SIGN_ID}" ] || echo "NOTE: GUCEF_MACOS_INSTALLER_SIGN_IDENTITY is blank: the package will be unsigned." >&2

WORK="${GUCEF_PKG_WORK_DIR:-${TMPDIR:-/tmp}/gucef-lab-pkg-${ARCH}}"
WORK="${WORK%/}"
[ -n "${WORK}" ] && [ "${WORK}" != "/" ] || fail "the working directory is not a safe path"
rm -rf "${WORK:?}"
mkdir -p "${WORK}/root-core" "${WORK}/root-runner" "${WORK}/root-linux-node" "${WORK}/scripts-core" "${WORK}/scripts-finish" \
    "${WORK}/resources" "${WORK}/packages" || fail "cannot write ${WORK}"

# ---- the roots of the components: what lands in INSTALL_LOCATION
# runner: what --with-runner needs; linux node: what --with-linux-node needs; core: the rest of the medium
cp -R "${MEDIUM}/." "${WORK}/root-core/" || fail "cannot copy the medium"
for item in forgejo-runner runner-handlers runner-sync.sh; do
    if [ -e "${WORK}/root-core/${item}" ]; then mv "${WORK}/root-core/${item}" "${WORK}/root-runner/${item}"; fi
done
[ -e "${WORK}/root-runner/forgejo-runner" ] || fail "the medium has no forgejo-runner directory"
if [ -e "${WORK}/root-core/linux-node" ]; then mv "${WORK}/root-core/linux-node" "${WORK}/root-linux-node/linux-node"; fi
[ -e "${WORK}/root-linux-node/linux-node" ] || fail "the medium has no linux-node directory"
cp "${MEDIUM}/README.txt" "${WORK}/resources/README.txt"

# ---- the scripts
# The optional components are removed before an installation, so a choice that is no longer made leaves nothing behind.
cat > "${WORK}/scripts-core/preinstall" <<'PREINSTALL'
#!/bin/bash
D="/usr/local/share/gucef-lab-installer"
rm -rf "${D:?}/forgejo-runner" "${D:?}/runner-handlers" "${D:?}/linux-node" "${D:?}/payload"
rm -f "${D:?}/runner-sync.sh" "${D:?}/install.sh" "${D:?}/uninstall.sh"
exit 0
PREINSTALL
cat > "${WORK}/scripts-finish/postinstall" <<'POSTINSTALL'
#!/bin/bash
# The last package of the installer: runs the installation of the medium for the user that is logged in at this Mac.
D="/usr/local/share/gucef-lab-installer"
LOG="/var/log/gucef-lab-installer.log"
exec >> "${LOG}" 2>&1
echo "== $(date -u +%Y-%m-%dT%H:%M:%SZ) installing the lab from ${D}"

USER_NAME="$(stat -f%Su /dev/console)"
if [ -z "${USER_NAME}" ] || [ "${USER_NAME}" = "root" ] || [ "${USER_NAME}" = "loginwindow" ]; then
    echo "ERROR: nobody is logged in at this Mac: the lab link belongs to a user. Run, as that user:  bash ${D}/install.sh"
    exit 1
fi
USER_ID="$(id -u "${USER_NAME}")"
ARGS=()
[ -d "${D}/forgejo-runner" ] && ARGS+=(--with-runner)
[ -d "${D}/linux-node" ] && ARGS+=(--with-linux-node)
# no terminal here: without a secret on the medium the machine waits for approval on the hub
[ -s "${D}/lab-secret" ] || ARGS+=(--approval)
echo "user ${USER_NAME}, arguments: ${ARGS[*]}"

launchctl asuser "${USER_ID}" sudo -u "${USER_NAME}" -H bash "${D}/install.sh" "${ARGS[@]}"
RESULT=$?
echo "install.sh ended with ${RESULT}"
exit "${RESULT}"
POSTINSTALL
chmod 755 "${WORK}/scripts-core/preinstall" "${WORK}/scripts-finish/postinstall"

# ---- distribution.xml: the page with the choices
cat > "${WORK}/distribution.xml" <<DISTRIBUTION
<?xml version="1.0" encoding="utf-8"?>
<installer-gui-script minSpecVersion="2">
    <title>GUCEF lab</title>
    <readme file="README.txt" mime-type="text/plain"/>
    <options customize="allow" require-scripts="false" hostArchitectures="${ARCH}"/>
    <domains enable_anywhere="false" enable_currentUserHome="false" enable_localSystem="true"/>
    <choices-outline>
        <line choice="core"/>
        <line choice="runner"/>
        <line choice="linuxnode"/>
        <line choice="finish"/>
    </choices-outline>
    <choice id="core" title="Lab link and MCP services" description="The lab link of this Mac, the CI MCP server and the local LLM MCP server, installed for the user that is logged in." enabled="false" selected="true">
        <pkg-ref id="${PKG_ID}.core"/>
    </choice>
    <choice id="runner" title="Forgejo build runner" description="Takes the macOS builds of the lab. The lab link gets the address, the registration token and the labels from the lab." start_selected="true">
        <pkg-ref id="${PKG_ID}.runner"/>
    </choice>
    <choice id="linuxnode" title="Linux node (k3s)" description="Runs a k3s agent node of the cluster in a Linux virtual machine of this Mac (Lima, Apple's Virtualization framework). Needs a one time administrator step, see the README." start_selected="false">
        <pkg-ref id="${PKG_ID}.linuxnode"/>
    </choice>
    <choice id="finish" visible="false" selected="true">
        <pkg-ref id="${PKG_ID}.finish"/>
    </choice>
    <pkg-ref id="${PKG_ID}.core" version="${VERSION}" onConclusion="none">core.pkg</pkg-ref>
    <pkg-ref id="${PKG_ID}.runner" version="${VERSION}" onConclusion="none">runner.pkg</pkg-ref>
    <pkg-ref id="${PKG_ID}.linuxnode" version="${VERSION}" onConclusion="none">linuxnode.pkg</pkg-ref>
    <pkg-ref id="${PKG_ID}.finish" version="${VERSION}" onConclusion="none">finish.pkg</pkg-ref>
</installer-gui-script>
DISTRIBUTION

PKG_NAME="gucefLab-${VERSION}-${ARCH}.pkg"
if ${DRY_RUN}; then
    echo "Dry run: the working directory is ${WORK}"
    echo "  would write ${OUTPUT}/${PKG_NAME} ($([ -n "${SIGN_ID}" ] && echo signed || echo unsigned))"
    exit 0
fi

# ---- the packages and the installer
echo "== Component packages"
pkgbuild --root "${WORK}/root-core" --identifier "${PKG_ID}.core" --version "${VERSION}" --install-location "${INSTALL_LOCATION}" \
    --ownership recommended --scripts "${WORK}/scripts-core" "${WORK}/packages/core.pkg" > /dev/null || fail "pkgbuild of core failed"
pkgbuild --root "${WORK}/root-runner" --identifier "${PKG_ID}.runner" --version "${VERSION}" --install-location "${INSTALL_LOCATION}" \
    --ownership recommended "${WORK}/packages/runner.pkg" > /dev/null || fail "pkgbuild of runner failed"
pkgbuild --root "${WORK}/root-linux-node" --identifier "${PKG_ID}.linuxnode" --version "${VERSION}" --install-location "${INSTALL_LOCATION}" \
    --ownership recommended "${WORK}/packages/linuxnode.pkg" > /dev/null || fail "pkgbuild of linuxnode failed"
# no payload: only the script that runs last
pkgbuild --nopayload --identifier "${PKG_ID}.finish" --version "${VERSION}" --scripts "${WORK}/scripts-finish" \
    "${WORK}/packages/finish.pkg" > /dev/null || fail "pkgbuild of finish failed"

echo "== Installer"
SIGN_ARGS=()
[ -n "${SIGN_ID}" ] && SIGN_ARGS=(--sign "${SIGN_ID}" --timestamp)
rm -f "${OUTPUT:?}/${PKG_NAME:?}"
productbuild --distribution "${WORK}/distribution.xml" --package-path "${WORK}/packages" --resources "${WORK}/resources" \
    "${SIGN_ARGS[@]}" "${OUTPUT}/${PKG_NAME}" || fail "productbuild failed"

if [ -n "${NOTARY_PROFILE}" ]; then
    echo "== Notarizing (a few minutes)"
    xcrun notarytool submit "${OUTPUT}/${PKG_NAME}" --keychain-profile "${NOTARY_PROFILE}" --wait || fail "notarization failed" "xcrun notarytool log <id> --keychain-profile ${NOTARY_PROFILE} says why."
    xcrun stapler staple "${OUTPUT}/${PKG_NAME}" || fail "stapling failed"
fi

echo
echo "Installer: ${OUTPUT}/${PKG_NAME} ($([ -n "${SIGN_ID}" ] && echo signed || echo "unsigned: opens through right click, Open")$([ -n "${NOTARY_PROFILE}" ] && echo ", notarized"))"
echo "Log of an installation on a Mac: /var/log/gucef-lab-installer.log"
