#!/usr/bin/env python3
# The parts of ci_nuget.sh that are easier in Python: making a .nupkg or .snupkg of a tree of files, reading what a NuGet v3
# feed says, and writing the package set of a run.
#
# usage: ci_nuget_tools.py pack --id ID --version V --tree DIR --out FILE [--description TEXT] [--commit SHA] [--repository URL]
#                          [--dependency ID:RANGE]... [--symbols]
#   Packs the files of DIR (relative paths, symbolic links as links) into FILE. The archive is the same for the same input:
#   entries are sorted, and time stamps are fixed. It holds the .nuspec, [Content_Types].xml and _rels/.rels a NuGet client
#   needs. With --symbols only the .pdb files are packed, as a symbol package (.snupkg); exit code 3 when DIR has none.
#   Prints one line of JSON: file, sha256 (hex) and sha512 (base64, as the registration resource of a feed gives it).
#
# usage: ci_nuget_tools.py resource --file INDEX.json --type TYPE
#   Prints the URL of the resource of that type from a NuGet v3 service index. Exit code 1 when it has none.
#
# usage: ci_nuget_tools.py versions --file FLAT-CONTAINER-INDEX.json
#   Prints the versions of a package as the flat container resource (<base>/<id>/index.json) lists them, one per line.
#
# usage: ci_nuget_tools.py version --suffix SUFFIX
#   Turns the version suffix of ci_package_plan.py (<commit time>.g<commit>) into a NuGet version: 0.1.<commit time>. A
#   build metadata part of a version is dropped by NuGet, so the commit time is the patch number: it sorts like the time.
#
# usage: ci_nuget_tools.py dependencies --file NUPKG
#   Prints the ids a package depends on according to its .nuspec, comma separated.
#
# usage: ci_nuget_tools.py write-set --packages TSV --hashes TSV --snapshot ID --revision SHA --out FILE
#   The package set of the feed, in the form ci_package_set.py writes and CIPackageProvider::ReadPackageSet reads.
#   PACKAGES: one line per package of the set, tab separated: id, version, module, tool (true or false).
#   HASHES: one line per package, tab separated: id, version, sha256 (hex) of the .nupkg, ids it depends on (comma separated).
#   Fails when HASHES lacks a package of PACKAGES.
import argparse
import base64
import hashlib
import json
import os
import re
import stat
import sys
import xml.etree.ElementTree as ET
import zipfile
from xml.sax.saxutils import escape, quoteattr

# 1980-01-01, the first date a zip file can hold
ZIP_EPOCH = (1980, 1, 1, 0, 0, 0)


def location_of(package, version):
    package, version = package.lower(), version.lower()
    return "%s/%s/%s.%s.nupkg" % (package, version, package, version)


def nuspec(args, symbols):
    lines = ['<?xml version="1.0" encoding="utf-8"?>',
             '<package xmlns="http://schemas.microsoft.com/packaging/2013/05/nuspec.xsd">',
             "  <metadata>",
             "    <id>%s</id>" % escape(args.id),
             "    <version>%s</version>" % escape(args.version),
             "    <authors>GUCEF</authors>",
             "    <description>%s</description>" % escape(args.description or args.id)]
    if symbols:
        lines.append('    <packageTypes><packageType name="SymbolsPackage" /></packageTypes>')
    else:
        lines.append('    <packageTypes><packageType name="DotnetPlatform" /></packageTypes>')
    if args.repository or args.commit:
        lines.append("    <repository type=\"git\"%s%s />" % (" url=%s" % quoteattr(args.repository) if args.repository else "",
                                                             " commit=%s" % quoteattr(args.commit) if args.commit else ""))
    if args.dependency and not symbols:
        lines.append("    <dependencies>")
        for dependency in args.dependency:
            name, _, version_range = dependency.partition(":")
            lines.append("      <dependency id=%s%s />" % (quoteattr(name), " version=%s" % quoteattr(version_range) if version_range else ""))
        lines.append("    </dependencies>")
    lines += ["  </metadata>", "</package>", ""]
    return "\n".join(lines)


CONTENT_TYPES = ('<?xml version="1.0" encoding="utf-8"?>\n'
                 '<Types xmlns="http://schemas.openxmlformats.org/package/2006/content-types">\n'
                 '  <Default Extension="rels" ContentType="application/vnd.openxmlformats-package.relationships+xml" />\n'
                 '  <Default Extension="nuspec" ContentType="application/octet" />\n'
                 '  <Default Extension="pdb" ContentType="application/octet" />\n'
                 '  <Default Extension="debug" ContentType="application/octet" />\n'
                 '  <Default Extension="h" ContentType="application/octet" />\n'
                 '  <Default Extension="cmake" ContentType="application/octet" />\n'
                 '  <Default Extension="xml" ContentType="application/octet" />\n'
                 '  <Default Extension="so" ContentType="application/octet" />\n'
                 '  <Default Extension="a" ContentType="application/octet" />\n'
                 '  <Default Extension="dll" ContentType="application/octet" />\n'
                 '  <Default Extension="lib" ContentType="application/octet" />\n'
                 '</Types>\n')


def rels(nuspec_name):
    return ('<?xml version="1.0" encoding="utf-8"?>\n'
            '<Relationships xmlns="http://schemas.openxmlformats.org/package/2006/relationships">\n'
            '  <Relationship Type="http://schemas.microsoft.com/packaging/2010/07/manifest" Target="/%s" Id="R1" />\n'
            '</Relationships>\n' % nuspec_name)


def add(archive, name, data, mode):
    info = zipfile.ZipInfo(name, ZIP_EPOCH)
    info.create_system = 3
    info.external_attr = (mode & 0xFFFF) << 16
    info.compress_type = zipfile.ZIP_STORED if stat.S_ISLNK(mode) else zipfile.ZIP_DEFLATED
    archive.writestr(info, data)


def files_of(tree, only_pdb):
    found = []
    for directory, subdirs, names in os.walk(tree):
        subdirs.sort()
        for name in sorted(names + [d for d in subdirs if os.path.islink(os.path.join(directory, d))]):
            path = os.path.join(directory, name)
            relative = os.path.relpath(path, tree).replace(os.sep, "/")
            if only_pdb and not relative.lower().endswith(".pdb"):
                continue
            found.append((relative, path))
    return sorted(found)


def pack(args):
    symbols = args.symbols
    files = files_of(args.tree, symbols)
    if symbols and not files:
        return 3
    if not re.fullmatch(r"[A-Za-z0-9][A-Za-z0-9._-]*", args.id):
        sys.exit("ci_nuget_tools: %r is not a package id" % args.id)
    nuspec_name = args.id + ".nuspec"
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with zipfile.ZipFile(args.out, "w") as archive:
        add(archive, "[Content_Types].xml", CONTENT_TYPES, 0o100644)
        add(archive, "_rels/.rels", rels(nuspec_name), 0o100644)
        add(archive, nuspec_name, nuspec(args, symbols), 0o100644)
        for relative, path in files:
            if relative in ("[Content_Types].xml", nuspec_name) or relative.startswith(("_rels/", "package/")):
                sys.exit("ci_nuget_tools: %s of the tree is reserved for the package itself" % relative)
            if os.path.islink(path):
                add(archive, relative, os.readlink(path), 0o120777)
            else:
                with open(path, "rb") as f:
                    add(archive, relative, f.read(), 0o100755 if os.stat(path).st_mode & 0o111 else 0o100644)
    with open(args.out, "rb") as f:
        data = f.read()
    print(json.dumps({"file": args.out, "sha256": hashlib.sha256(data).hexdigest(),
                      "sha512": base64.b64encode(hashlib.sha512(data).digest()).decode("ascii")}))
    return 0


def resource(args):
    with open(args.file, encoding="utf-8-sig") as f:
        index = json.load(f)
    for entry in index.get("resources", []):
        types = entry.get("@type")
        types = types if isinstance(types, list) else [types]
        if args.type in types and entry.get("@id"):
            print(entry["@id"])
            return 0
    return 1


def versions(args):
    with open(args.file, encoding="utf-8-sig") as f:
        for version in json.load(f).get("versions", []):
            print(version)
    return 0


def version(args):
    match = re.fullmatch(r"(\d+)\.g[0-9a-f]+", args.suffix)
    if not match:
        sys.exit("ci_nuget_tools: %r is not a version suffix of ci_package_plan.py" % args.suffix)
    print("0.1.%s" % match.group(1))
    return 0


def dependencies(args):
    with zipfile.ZipFile(args.file) as archive:
        names = [n for n in archive.namelist() if n.endswith(".nuspec") and "/" not in n]
        if len(names) != 1:
            sys.exit("ci_nuget_tools: %s has no single .nuspec" % args.file)
        root = ET.fromstring(archive.read(names[0]))
    ids = []
    for element in root.iter():
        if element.tag.endswith("dependency") and element.get("id") and element.get("id") not in ids:
            ids.append(element.get("id"))
    print(",".join(ids))
    return 0


def read_rows(file_name):
    with open(file_name, encoding="utf-8") as f:
        return [line.rstrip("\n").split("\t") for line in f if line.strip()]


def write_set(args):
    hashes = {}
    for fields in read_rows(args.hashes):
        fields += [""] * (4 - len(fields))
        hashes[(fields[0], fields[1])] = fields[2:4]
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             "<PackageSet Snapshot=%s SourceRevision=%s Feed=\"nuget\">" % (quoteattr(args.snapshot), quoteattr(args.revision))]
    missing = []
    for package, version, module, tool in sorted(set(map(tuple, read_rows(args.packages)))):
        found = hashes.get((package, version))
        if not found or not found[0]:
            missing.append("%s %s" % (package, version))
            continue
        attributes = [("Name", package), ("Version", version), ("Location", location_of(package, version)),
                      ("Checksum", "sha256:" + found[0]), ("Modules", module),
                      ("Depends", found[1].replace(",", ";")), ("Provides", "")]
        if tool == "true":
            attributes.append(("Tool", "true"))
        lines.append("  <Package %s />" % " ".join("%s=%s" % (k, quoteattr(v)) for k, v in attributes))
    if missing:
        sys.exit("ci_nuget_tools: no checksum of: %s" % ", ".join(missing))
    lines.append("</PackageSet>")
    with open(args.out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    return 0


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    packer = commands.add_parser("pack")
    for name in ("id", "version", "tree", "out"):
        packer.add_argument("--" + name, required=True)
    for name in ("description", "commit", "repository"):
        packer.add_argument("--" + name)
    packer.add_argument("--dependency", action="append", default=[])
    packer.add_argument("--symbols", action="store_true")
    finder = commands.add_parser("resource")
    finder.add_argument("--file", required=True)
    finder.add_argument("--type", required=True)
    lister = commands.add_parser("versions")
    lister.add_argument("--file", required=True)
    numbering = commands.add_parser("version")
    numbering.add_argument("--suffix", required=True)
    deps = commands.add_parser("dependencies")
    deps.add_argument("--file", required=True)
    writer = commands.add_parser("write-set")
    for name in ("packages", "hashes", "snapshot", "revision", "out"):
        writer.add_argument("--" + name, required=True)
    args = parser.parse_args()
    sys.exit({"pack": pack, "resource": resource, "versions": versions, "version": version, "dependencies": dependencies, "write-set": write_set}[args.command](args))


if __name__ == "__main__":
    main()
