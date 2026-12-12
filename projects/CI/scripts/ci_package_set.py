#!/usr/bin/env python3
# A package set is the list of packages of one CI run that passed all tests: every module with its runtime and -dev
# package, pinned to a version and a checksum. A build that uses published packages locks one such set
# (ProjectGenerator packages=update), so it always gets packages that were built and tested together.
#
# usage: ci_package_set.py write --index PACKAGES --packages TSV --snapshot ID --revision SHA --distribution NAME --out FILE
#   PACKAGES   the apt index of the feed (the file 'Packages'), which has the file name, checksum and dependencies
#   TSV        one line per package of the set, tab separated: package, version, module, tool (true or false)
# Writes the set. Fails when the index lacks one of the packages.
#
# usage: ci_package_set.py write-conan --revisions TSV --packages TSV --snapshot ID --revision SHA --out FILE
#   The same set for a Conan feed. Conan has no package index file: REVISIONS has one line per package, tab separated:
#   package, version, recipe revision, package id, package revision, the packages it depends on (comma separated). The
#   Location of a package is its Conan reference name/version#recipe revision:package id#package revision, which names one
#   binary, and its Checksum is conan-prev:<package revision>, the content hash Conan computes of the binary.
#
# usage: ci_package_set.py covers NEW OLD
# Exit code 0 when the set NEW has every package name the set OLD has, so that it can take its place as the latest.
#
# usage: ci_package_set.py has SET TSV
# Prints the module of every line of TSV (as above) whose package and version the set SET does not have.
import argparse
import re
import sys
import xml.etree.ElementTree as ET
from xml.sax.saxutils import quoteattr


def read_index(file_name):
    """{(package, version): fields}"""
    packages, fields = {}, {}
    with open(file_name, encoding="utf-8", errors="replace") as f:
        for line in list(f) + [""]:
            line = line.rstrip("\r\n")
            if not line:
                if "Package" in fields and "Version" in fields:
                    packages[(fields["Package"], fields["Version"])] = fields
                fields = {}
            elif not line.startswith((" ", "\t")):
                key, _, value = line.partition(":")
                fields[key] = value.strip()
    return packages


def package_names(field):
    """'a (= 1), b | c' gives a, b, c"""
    names = (re.split(r"[ (:]", part.strip(), maxsplit=1)[0] for part in re.split(r"[,|]", field))
    return [n for n in names if n]


def read_rows(file_name):
    with open(file_name, encoding="utf-8") as f:
        return [line.rstrip("\n").split("\t") for line in f if line.strip()]


def read_set(file_name):
    return {(p.get("Name"), p.get("Version")) for p in ET.parse(file_name).getroot().findall("Package")}


def write(args):
    index = read_index(args.index)
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             "<PackageSet Snapshot=%s SourceRevision=%s Distribution=%s>"
             % (quoteattr(args.snapshot), quoteattr(args.revision), quoteattr(args.distribution))]
    missing = []
    for package, version, module, tool in sorted(set(map(tuple, read_rows(args.packages)))):
        fields = index.get((package, version))
        if not fields or "SHA256" not in fields or "Filename" not in fields:
            missing.append("%s %s" % (package, version))
            continue
        attributes = [("Name", package), ("Version", version), ("Location", fields["Filename"]),
                      ("Checksum", "sha256:" + fields["SHA256"]), ("Modules", module),
                      ("Depends", ";".join(package_names(fields.get("Depends", "")))),
                      ("Provides", ";".join(package_names(fields.get("Provides", ""))))]
        if tool == "true":
            attributes.append(("Tool", "true"))
        lines.append("  <Package %s />" % " ".join("%s=%s" % (k, quoteattr(v)) for k, v in attributes))
    if missing:
        sys.exit("ci_package_set: the feed does not have: %s" % ", ".join(missing))
    lines.append("</PackageSet>")
    with open(args.out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def write_conan(args):
    revisions = {}
    for fields in read_rows(args.revisions):
        revisions[(fields[0], fields[1])] = fields[2:] + [""] * (5 - len(fields[2:]))
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             "<PackageSet Snapshot=%s SourceRevision=%s Feed=\"conan\">" % (quoteattr(args.snapshot), quoteattr(args.revision))]
    missing = []
    for package, version, module, tool in sorted(set(map(tuple, read_rows(args.packages)))):
        found = revisions.get((package, version))
        if not found or not found[0] or not found[1] or not found[2]:
            missing.append("%s %s" % (package, version))
            continue
        recipe_revision, package_id, package_revision, depends = found[:4]
        attributes = [("Name", package), ("Version", version),
                      ("Location", "%s/%s#%s:%s#%s" % (package, version, recipe_revision, package_id, package_revision)),
                      ("Checksum", "conan-prev:" + package_revision), ("Modules", module),
                      ("Depends", depends.replace(",", ";")), ("Provides", "")]
        if tool == "true":
            attributes.append(("Tool", "true"))
        lines.append("  <Package %s />" % " ".join("%s=%s" % (k, quoteattr(v)) for k, v in attributes))
    if missing:
        sys.exit("ci_package_set: the feed does not have: %s" % ", ".join(missing))
    lines.append("</PackageSet>")
    with open(args.out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    writer = commands.add_parser("write")
    for name in ("index", "packages", "snapshot", "revision", "distribution", "out"):
        writer.add_argument("--" + name, required=True)
    conan = commands.add_parser("write-conan")
    for name in ("revisions", "packages", "snapshot", "revision", "out"):
        conan.add_argument("--" + name, required=True)
    covers = commands.add_parser("covers")
    covers.add_argument("new")
    covers.add_argument("old")
    has = commands.add_parser("has")
    has.add_argument("set")
    has.add_argument("packages")
    args = parser.parse_args()

    if args.command == "write":
        write(args)
    elif args.command == "write-conan":
        write_conan(args)
    elif args.command == "covers":
        missing = {n for n, _ in read_set(args.old)} - {n for n, _ in read_set(args.new)}
        if missing:
            print("ci_package_set: not in the new set: %s" % ", ".join(sorted(missing)))
            sys.exit(1)
    else:
        present = read_set(args.set)
        for module in sorted({m for p, v, m, _ in read_rows(args.packages) if m and (p, v) not in present}):
            print(module)


if __name__ == "__main__":
    main()
