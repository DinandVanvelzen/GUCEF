#!/bin/bash
# What ci_rpm.sh and the tests of the RPM package provider share: making an rpm of a directory tree, and splitting the
# debug symbols of binaries off. Sourced, not executed. Needs rpmbuild (package rpm on Debian, rpm-build elsewhere).

# rpm_is_elf <file>: a regular file that is an ELF binary
rpm_is_elf() { [ -f "$1" ] && [ ! -L "$1" ] && [ "$(head -c 4 "$1" | od -An -tx1 | tr -d ' \n')" = "7f454c46" ]; }

# rpm_split_debug <tree> <debug tree>: moves the debug symbols of the binaries of a tree into <debug tree>/usr/lib/debug,
# where they are found by build id
rpm_split_debug()
{
    local tree="$1" debug="$2" file id
    while IFS= read -r -d '' file; do
        rpm_is_elf "${file}" || continue
        id="$(readelf -n "${file}" 2>/dev/null | sed -n 's/.*Build ID: *\([0-9a-f]*\).*/\1/p' | head -n 1)"
        if [ -z "${id}" ]; then
            echo "WARNING: ${file##*/} has no build id, its debug symbols stay in it"
            continue
        fi
        mkdir -p "${debug}/usr/lib/debug/.build-id/${id:0:2}"
        objcopy --only-keep-debug --compress-debug-sections "${file}" "${debug}/usr/lib/debug/.build-id/${id:0:2}/${id:2}.debug" || return 1
        strip --strip-unneeded "${file}" || return 1
    done < <(find "${tree}" -type f -print0)
}

# rpm_pack <out dir> <name> <version> <release> <arch> <tree> <summary> <requires> <provides> <work dir>: makes the rpm of the
# files of <tree>, which are installed at the same paths. <requires> and <provides> hold one dependency per line
# ("name" or "name = version-release"). Files are owned by root; ELF dependencies of the binaries are added by rpm. The rpm is
# <out dir>/<name>-<version>-<release>.<arch>.rpm, gzip compressed so that older rpm2cpio can unpack it. Uses
# <work dir>/rpmbuild-<name> and removes it
rpm_pack()
{
    local out="$1" name="$2" version="$3" release="$4" arch="$5" tree="$6" summary="$7" requires="$8" provides="$9" work="${10}"
    local top="${work}/rpmbuild-${name}" spec line file
    mkdir -p "${top}/SPECS" "${top}/BUILD" "${top}/RPMS" "${out}"
    # the files of the package: everything but directories
    {
        echo '%defattr(-,root,root,-)'
        while IFS= read -r -d '' file; do
            case "${file}" in
                *[[:space:]%\*\?\[\]\"\'\$\\]*) echo "rpm_pack: ${name}: the file name '${file}' has a character rpm cannot list" >&2; return 1 ;;
            esac
            echo "${file#${tree}}"
        done < <(find "${tree}" ! -type d -print0 | sort -z)
    } > "${top}/files.list" || return 1
    {
        echo '%global debug_package %{nil}'
        echo '%global __os_install_post %{nil}'
        echo '%global _build_id_links none'
        echo '%global _binaries_in_noarch_packages_terminate_build 0'
        echo "Name: ${name}"
        echo "Version: ${version}"
        echo "Release: ${release}"
        echo "Summary: ${summary}"
        echo "License: Apache-2.0"
        echo "Vendor: GUCEF CI"
        [ "${arch}" = "noarch" ] && echo "BuildArch: noarch"
        while IFS= read -r line; do [ -n "${line}" ] && echo "Requires: ${line}"; done <<< "${requires}"
        while IFS= read -r line; do [ -n "${line}" ] && echo "Provides: ${line}"; done <<< "${provides}"
        echo "%description"
        echo "${summary}"
        echo "%install"
        echo 'mkdir -p %{buildroot}'
        echo 'cp -a %{gucef_tree}/. %{buildroot}/'
        echo "%files -f ${top}/files.list"
    } > "${top}/SPECS/${name}.spec"
    # the build checks of rpm for rpaths do not apply: the binaries find each other through $ORIGIN relative paths
    QA_RPATHS=0x003f rpmbuild -bb --quiet \
        --define "_topdir ${top}" --define "_rpmdir ${out}" --define "_build_name_fmt %%{NAME}-%%{VERSION}-%%{RELEASE}.%%{ARCH}.rpm" \
        --define "_binary_payload w9.gzdio" --define "gucef_tree ${tree}" \
        "${top}/SPECS/${name}.spec" > "${top}/build.log" 2>&1 || { tail -n 30 "${top}/build.log"; return 1; }
    rm -rf "${top}"
    [ -f "${out}/${name}-${version}-${release}.${arch}.rpm" ]
}
