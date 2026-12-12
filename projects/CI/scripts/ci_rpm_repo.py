#!/usr/bin/env python3
# The RPM repository metadata side of ci_rpm.sh: what a repository holds, a repository of a dir of rpm files for a dry run
# and the tests, and the package set of a run.
#
# usage: ci_rpm_repo.py index BASE [--header-file FILE] [--save FILE]
#   Prints name_version-release of every package of the repository at BASE (a http(s) or file URL, or a dir; the dir with
#   repodata/). --header-file holds a header line sent with every request ("Authorization: token ..."); --save writes the
#   primary metadata, decompressed, there. Exit code 4 when the repository has no repomd.xml (no packages yet).
#
# usage: ci_rpm_repo.py make-repo DIR
#   Writes DIR/repodata/primary.xml.gz and repomd.xml for the *.rpm files in DIR, as createrepo_c does for what ci_rpm.sh makes.
#   Needs the rpm program.
#
# usage: ci_rpm_repo.py write-set --primary FILE --packages TSV --snapshot ID --revision SHA --distribution NAME --out FILE
#   TSV  one line per package of the set, tab separated: package, version-release, module, tool (true or false)
#   Writes the package set (as ci_package_set.py does for Debian feeds) from the primary metadata of the repository. Fails when
#   the repository lacks one of the packages.
import argparse
import gzip
import hashlib
import os
import re
import subprocess
import sys
import urllib.error
import urllib.request
import xml.etree.ElementTree as ET
from xml.sax.saxutils import escape, quoteattr

COMMON = "{http://linux.duke.edu/metadata/common}"
RPM = "{http://linux.duke.edu/metadata/rpm}"
REPO = "{http://linux.duke.edu/metadata/repo}"
MODULE_PREFIX = "gucef-module("


def read_bytes(base, relative, header):
    """The content of base/relative: a file or a URL. None when it does not exist"""
    if "://" in base and not base.startswith("file://"):
        request = urllib.request.Request(base.rstrip("/") + "/" + relative)
        if header:
            key, _, value = header.partition(":")
            request.add_header(key.strip(), value.strip())
        try:
            with urllib.request.urlopen(request, timeout=120) as response:
                return response.read()
        except urllib.error.HTTPError as e:
            if e.code == 404:
                return None
            raise
    path = os.path.join(base[7:] if base.startswith("file://") else base, relative)
    if not os.path.isfile(path):
        return None
    with open(path, "rb") as f:
        return f.read()


def read_header(file_name):
    if not file_name:
        return None
    with open(file_name, encoding="utf-8") as f:
        return f.readline().strip()


def read_primary(base, header):
    """The decompressed primary metadata of the repository at base, None without a repomd.xml"""
    repomd = read_bytes(base, "repodata/repomd.xml", header)
    if repomd is None:
        return None
    for data in ET.fromstring(repomd).iter(REPO + "data"):
        if data.get("type") != "primary":
            continue
        location = data.find(REPO + "location").get("href")
        content = read_bytes(base, location, header)
        if content is None:
            sys.exit("ci_rpm_repo: the repository lists %s but does not have it" % location)
        checksum = data.find(REPO + "checksum")
        if checksum is not None and checksum.get("type") == "sha256" and hashlib.sha256(content).hexdigest() != (checksum.text or "").strip().lower():
            sys.exit("ci_rpm_repo: %s does not match its checksum in repomd.xml" % location)
        if location.endswith(".gz"):
            content = gzip.decompress(content)
        elif location.endswith(".xz"):
            import lzma
            content = lzma.decompress(content)
        return content
    sys.exit("ci_rpm_repo: the repomd.xml has no primary metadata")


def version_of(package):
    version = package.find(COMMON + "version")
    epoch = version.get("epoch", "0")
    text = "%s-%s" % (version.get("ver"), version.get("rel"))
    return text if epoch in ("", "0") else "%s:%s" % (epoch, text)


def entries(package, kind):
    format_ = package.find(COMMON + "format")
    if format_ is None or format_.find(RPM + kind) is None:
        return []
    return [e.get("name") for e in format_.find(RPM + kind).iter(RPM + "entry") if e.get("name")]


def packages_of(primary):
    result = []
    for package in ET.fromstring(primary).iter(COMMON + "package"):
        if package.findtext(COMMON + "arch") in ("src", "nosrc"):
            continue
        result.append(package)
    return result


def index(args):
    primary = read_primary(args.base, read_header(args.header_file))
    if primary is None:
        sys.exit(4)
    if args.save:
        with open(args.save, "wb") as f:
            f.write(primary)
    for package in packages_of(primary):
        print("%s_%s" % (package.findtext(COMMON + "name"), version_of(package)))


def query(file_name, fields):
    return subprocess.run(["rpm", "-qp", "--nosignature", "--qf", fields, file_name], check=True, stdout=subprocess.PIPE,
                          universal_newlines=True).stdout


def make_repo(args):
    names = sorted(n for n in os.listdir(args.dir) if n.endswith(".rpm"))
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             '<metadata xmlns="http://linux.duke.edu/metadata/common" xmlns:rpm="http://linux.duke.edu/metadata/rpm" packages="%d">' % len(names)]
    for name in names:
        path = os.path.join(args.dir, name)
        # one line per fact: name, epoch, version, release, arch, summary, license, size; then the dependency lists
        head = query(path, "%{NAME}\\t%|EPOCH?{%{EPOCH}}:{0}|\\t%{VERSION}\\t%{RELEASE}\\t%{ARCH}\\t%{SUMMARY}\\t%{LICENSE}\\t%{SIZE}").split("\t")
        provides = [l for l in query(path, "[%{PROVIDENAME}\\n]").split("\n") if l]
        requires = [l for l in query(path, "[%{REQUIRENAME}\\n]").split("\n") if l]
        with open(path, "rb") as f:
            digest = hashlib.sha256(f.read()).hexdigest()
        pkg_name, epoch, version, release, arch, summary, license_, size = head
        lines += ['<package type="rpm">',
                  "  <name>%s</name>" % escape(pkg_name), "  <arch>%s</arch>" % escape(arch),
                  '  <version epoch="%s" ver="%s" rel="%s"/>' % (epoch, escape(version), escape(release)),
                  '  <checksum type="sha256" pkgid="YES">%s</checksum>' % digest,
                  "  <summary>%s</summary>" % escape(summary), "  <description>%s</description>" % escape(summary),
                  '  <size package="%d" installed="%s" archive="%s"/>' % (os.path.getsize(path), size, size),
                  '  <location href="%s"/>' % escape(name), "  <format>", "    <rpm:license>%s</rpm:license>" % escape(license_)]
        for tag, items in (("provides", provides), ("requires", requires)):
            kept = [item for item in items if not item.startswith("rpmlib(")]
            if kept:
                lines.append("    <rpm:%s>" % tag)
                lines += ['      <rpm:entry name=%s/>' % quoteattr(d) for d in sorted(set(kept))]
                lines.append("    </rpm:%s>" % tag)
        lines += ["  </format>", "</package>"]
    lines.append("</metadata>")
    repodata = os.path.join(args.dir, "repodata")
    os.makedirs(repodata, exist_ok=True)
    primary = ("\n".join(lines) + "\n").encode("utf-8")
    compressed = gzip.compress(primary, mtime=0)
    primary_name = "repodata/%s-primary.xml.gz" % hashlib.sha256(compressed).hexdigest()
    with open(os.path.join(args.dir, primary_name), "wb") as f:
        f.write(compressed)
    repomd = ('<?xml version="1.0" encoding="UTF-8"?>\n<repomd xmlns="http://linux.duke.edu/metadata/repo" '
              'xmlns:rpm="http://linux.duke.edu/metadata/rpm">\n  <data type="primary">\n'
              '    <checksum type="sha256">%s</checksum>\n    <open-checksum type="sha256">%s</open-checksum>\n'
              '    <location href="%s"/>\n  </data>\n</repomd>\n'
              % (hashlib.sha256(compressed).hexdigest(), hashlib.sha256(primary).hexdigest(), primary_name))
    with open(os.path.join(repodata, "repomd.xml"), "w", encoding="utf-8") as f:
        f.write(repomd)


def read_rows(file_name):
    with open(file_name, encoding="utf-8") as f:
        return [line.rstrip("\n").split("\t") for line in f if line.strip()]


def write_set(args):
    with open(args.primary, "rb") as f:
        found = {}
        for package in packages_of(f.read()):
            found[(package.findtext(COMMON + "name"), version_of(package))] = package
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             "<PackageSet Snapshot=%s SourceRevision=%s Distribution=%s>"
             % (quoteattr(args.snapshot), quoteattr(args.revision), quoteattr(args.distribution))]
    missing = []
    for name, version, module, tool in sorted(set(map(tuple, read_rows(args.packages)))):
        package = found.get((name, version))
        checksum = package.find(COMMON + "checksum") if package is not None else None
        location = package.find(COMMON + "location") if package is not None else None
        if checksum is None or location is None or checksum.get("type") != "sha256":
            missing.append("%s %s" % (name, version))
            continue
        href = location.get("href")
        if location.get("{http://www.w3.org/XML/1998/namespace}base"):
            href = location.get("{http://www.w3.org/XML/1998/namespace}base").rstrip("/") + "/" + href
        depends = sorted({d for d in entries(package, "requires") if not d.startswith(("rpmlib(", "/"))})
        provides = sorted({p for p in entries(package, "provides") if p != name and not p.startswith(MODULE_PREFIX)})
        attributes = [("Name", name), ("Version", version), ("Location", href),
                      ("Checksum", "sha256:" + checksum.text.strip().lower()), ("Modules", module),
                      ("Depends", ";".join(depends)), ("Provides", ";".join(provides))]
        if tool == "true":
            attributes.append(("Tool", "true"))
        lines.append("  <Package %s />" % " ".join("%s=%s" % (k, quoteattr(v)) for k, v in attributes))
    if missing:
        sys.exit("ci_rpm_repo: the feed does not have: %s" % ", ".join(missing))
    lines.append("</PackageSet>")
    with open(args.out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    listing = commands.add_parser("index")
    listing.add_argument("base")
    listing.add_argument("--header-file")
    listing.add_argument("--save")
    repo = commands.add_parser("make-repo")
    repo.add_argument("dir")
    writer = commands.add_parser("write-set")
    for name in ("primary", "packages", "snapshot", "revision", "distribution", "out"):
        writer.add_argument("--" + name, required=True)
    args = parser.parse_args()
    {"index": index, "make-repo": make_repo, "write-set": write_set}[args.command](args)


if __name__ == "__main__":
    main()
