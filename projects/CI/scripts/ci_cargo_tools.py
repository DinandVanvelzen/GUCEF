#!/usr/bin/env python3
# Helpers of ci_cargo.sh: GUCEF module packages as Cargo crates. A crate here carries prebuilt libraries, headers and
# CMake packages instead of Rust sources; the layout is described in infra/k3s/forgejo/README.md (Cargo registry).
#
# usage: ci_cargo_tools.py crate --tree DIR --name NAME --version VERSION --module MODULE --kind KIND --out DIR
#            [--requires NAME=VERSION,...] [--description TEXT] [--revision SHA] [--lib-names A,B]
#   DIR holds the files of the crate: any of include/, lib/, share/ (the install tree of the module). Writes
#   <out>/<name>-<version>.crate (a gzip compressed tar, byte for byte the same for the same tree), the line the index of
#   the registry has for it (<name>-<version>.index.json) and the body of the publish request (<name>-<version>.publish).
#   KIND is shared, static, headers or files (the build files). The Cargo.toml has the [package.metadata.gucef] table
#   ProjectGenCargoPackages reads, and an include list with the dirs the crate holds, so that cargo packages and
#   publishes the files that are there.
#
# usage: ci_cargo_tools.py registry --crates DIR --out DIR --dl URL
#   Makes a registry of static files with the sparse layout from the *.crate and *.index.json files of DIR: config.json,
#   the index files by crate name prefix, and crates/<name>-<version>.crate. URL is where OUT is served from; the dl of
#   config.json is URL/crates/{crate}-{version}.crate. An index file that is there is extended, not replaced.
#
# usage: ci_cargo_tools.py publish --crates DIR --api URL [--header-file FILE]
#   Publishes every crate of DIR, or only NAME-VERSION with --only, with the publish API of Cargo registries
#   (PUT URL/api/v1/crates/new). The header file holds one line, the Authorization header. Prints one line per crate:
#   name, version, published or exists or failed.
#
# usage: ci_cargo_tools.py have --index URL --name NAME --version VERSION [--header-file FILE]
#   Exit code 0 when the index at URL has the version of the crate, 1 when it has not, 2 when it cannot be read.
#
# usage: ci_cargo_tools.py write-set --crates DIR --packages TSV --snapshot ID --revision SHA --out FILE
#            [--index URL] [--header-file FILE]
#   The package set of a run, as ci_package_set.py writes it for the other feeds. TSV has one line per crate, tab
#   separated: crate, version, module, tool (true or false). A crate DIR does not have is looked up in the index at URL.
import argparse
import gzip
import hashlib
import io
import json
import os
import re
import struct
import sys
import tarfile
import urllib.error
import urllib.request
from xml.sax.saxutils import quoteattr

CRATE_NAME = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{0,63}$")
SEMVER = re.compile(r"^\d+\.\d+\.\d+(-[0-9A-Za-z.-]+)?$")
# the top level dirs a crate can hold; each is listed in the include of the manifest when present
CONTENT_DIRS = ("include", "lib", "share")


def toml_string(value):
    return '"' + value.replace("\\", "\\\\").replace('"', '\\"').replace("\n", " ") + '"'


def toml_list(values):
    return "[" + ", ".join(toml_string(v) for v in values) + "]"


def index_path(name):
    name = name.lower()
    if len(name) <= 2:
        return "%d/%s" % (len(name), name)
    if len(name) == 3:
        return "3/%s/%s" % (name[0], name)
    return "%s/%s/%s" % (name[:2], name[2:4], name)


def tree_files(tree):
    """(relative path, absolute path) of every file, link and dir below the dirs the crate holds, sorted"""
    found = []
    for top in CONTENT_DIRS:
        base = os.path.join(tree, top)
        if not os.path.isdir(base):
            continue
        found.append(top)
        for root, dirs, files in os.walk(base):
            dirs.sort()
            for name in dirs + sorted(files):
                found.append(os.path.relpath(os.path.join(root, name), tree).replace(os.sep, "/"))
    return sorted(set(found))


def manifest(args, present):
    requires = [r for r in (args.requires or "").split(",") if r]
    lines = ["[package]",
             "name = " + toml_string(args.name),
             "version = " + toml_string(args.version),
             "edition = \"2021\"",
             "description = " + toml_string(args.description or "GUCEF module %s: prebuilt libraries, headers and CMake package" % args.module),
             "license = \"Apache-2.0\"",
             "include = " + toml_list(["Cargo.toml", "src/lib.rs"] + [d + "/**" for d in CONTENT_DIRS if d in present]),
             "",
             "[lib]",
             "path = \"src/lib.rs\"",
             "",
             "[package.metadata.gucef]",
             "module = " + toml_string(args.module),
             "kind = " + toml_string(args.kind)]
    if args.revision:
        lines.append("source-revision = " + toml_string(args.revision))
    if "include" in present:
        lines.append("include-dirs = [\"include\"]")
    if "lib" in present:
        lines.append("lib-dirs = [\"lib\"]")
        if args.kind == "shared":
            lines.append("runtime-lib-dirs = [\"lib\"]")
        if args.lib_names:
            lines.append("lib-names = " + toml_list(args.lib_names.split(",")))
        if os.path.isdir(os.path.join(args.tree, "lib", "cmake")):
            lines.append("cmake-prefix = \".\"")
    modules = os.path.join(args.tree, "share", "gucef", "modules")
    if os.path.isdir(modules):
        found = sorted(os.path.relpath(os.path.join(root, f), args.tree).replace(os.sep, "/")
                       for root, _, files in os.walk(modules) for f in files if f == "ModuleInfo.xml")
        if found:
            lines.append("module-info = " + toml_list(found))
    if args.kind == "files":
        lines.append("build-files-dir = \"share/gucef\"")
    lines += ["", "[dependencies]"]
    for requirement in requires:
        name, _, version = requirement.partition("=")
        lines.append("%s = { version = %s }" % (name, toml_string("=" + version)))
    return "\n".join(lines) + "\n", requires


def add_entry(archive, name, data=None, source=None, executable=False):
    info = tarfile.TarInfo(name)
    info.mtime = 0
    info.uid = info.gid = 0
    info.uname = info.gname = ""
    if source is not None and os.path.islink(source):
        info.type = tarfile.SYMTYPE
        info.linkname = os.readlink(source)
        info.mode = 0o777
        archive.addfile(info)
    elif source is not None and os.path.isdir(source):
        info.type = tarfile.DIRTYPE
        info.mode = 0o755
        archive.addfile(info)
    else:
        if data is None:
            with open(source, "rb") as f:
                data = f.read()
            executable = os.access(source, os.X_OK)
        info.size = len(data)
        info.mode = 0o755 if executable else 0o644
        archive.addfile(info, io.BytesIO(data))


def make_crate(args):
    if not CRATE_NAME.match(args.name) or not SEMVER.match(args.version):
        sys.exit("ci_cargo_tools: '%s' %s is not a valid crate name and version" % (args.name, args.version))
    files = tree_files(args.tree)
    present = {f for f in files if "/" not in f}
    text, requires = manifest(args, present)
    prefix = "%s-%s/" % (args.name, args.version)
    os.makedirs(args.out, exist_ok=True)
    crate_path = os.path.join(args.out, "%s-%s.crate" % (args.name, args.version))
    raw = io.BytesIO()
    with tarfile.open(fileobj=raw, mode="w", format=tarfile.PAX_FORMAT) as archive:
        add_entry(archive, prefix + "Cargo.toml", data=text.encode())
        add_entry(archive, prefix + "Cargo.toml.orig", data=text.encode())
        add_entry(archive, prefix + "src/lib.rs", data=b"// This crate carries prebuilt files, see Cargo.toml\n")
        for relative in files:
            add_entry(archive, prefix + relative, source=os.path.join(args.tree, relative))
    with open(crate_path, "wb") as f:
        # mtime 0 and no file name keep the archive the same for the same tree
        with gzip.GzipFile(filename="", mode="wb", fileobj=f, mtime=0, compresslevel=9) as gz:
            gz.write(raw.getvalue())
    with open(crate_path, "rb") as f:
        checksum = hashlib.sha256(f.read()).hexdigest()

    deps = []
    metadata_deps = []
    for requirement in requires:
        name, _, version = requirement.partition("=")
        deps.append({"name": name, "req": "=" + version, "features": [], "optional": False, "default_features": True,
                     "target": None, "kind": "normal", "registry": None, "package": None})
        metadata_deps.append({"name": name, "version_req": "=" + version, "features": [], "optional": False, "default_features": True,
                              "target": None, "kind": "normal", "registry": None, "explicit_name_in_toml": None})
    with open(os.path.join(args.out, "%s-%s.index.json" % (args.name, args.version)), "w", encoding="utf-8") as f:
        f.write(json.dumps({"name": args.name, "vers": args.version, "deps": deps, "cksum": checksum, "features": {},
                            "yanked": False, "links": None, "v": 2}, sort_keys=True) + "\n")
    publish = {"name": args.name, "vers": args.version, "deps": metadata_deps, "features": {}, "authors": [],
               "description": args.description or "GUCEF module %s" % args.module, "documentation": None, "homepage": None,
               "readme": None, "readme_file": None, "keywords": [], "categories": [], "license": "Apache-2.0", "license_file": None,
               "repository": None, "links": None}
    meta = json.dumps(publish).encode()
    with open(crate_path, "rb") as f:
        body = f.read()
    with open(os.path.join(args.out, "%s-%s.publish" % (args.name, args.version)), "wb") as f:
        f.write(struct.pack("<I", len(meta)) + meta + struct.pack("<I", len(body)) + body)
    print("%s\t%s\t%s" % (args.name, args.version, checksum))


def read_headers(path):
    headers = {}
    if path and os.path.exists(path):
        with open(path, encoding="utf-8") as f:
            for line in f:
                key, _, value = line.rstrip("\r\n").partition(":")
                if value:
                    headers[key.strip()] = value.strip()
    return headers


def crate_files(directory):
    return sorted(n[:-len(".index.json")] for n in os.listdir(directory) if n.endswith(".index.json"))


def read_index_line(directory, stem):
    with open(os.path.join(directory, stem + ".index.json"), encoding="utf-8") as f:
        return json.loads(f.readline())


def write_registry(args):
    os.makedirs(os.path.join(args.out, "crates"), exist_ok=True)
    with open(os.path.join(args.out, "config.json"), "w", encoding="utf-8") as f:
        json.dump({"dl": args.dl.rstrip("/") + "/crates/{crate}-{version}.crate"}, f)
        f.write("\n")
    for stem in crate_files(args.crates):
        entry = read_index_line(args.crates, stem)
        target = os.path.join(args.out, index_path(entry["name"]))
        os.makedirs(os.path.dirname(target), exist_ok=True)
        lines = []
        if os.path.exists(target):
            with open(target, encoding="utf-8") as f:
                lines = [line.rstrip("\n") for line in f if line.strip()]
        lines = [line for line in lines if json.loads(line)["vers"] != entry["vers"]]
        lines.append(json.dumps(entry, sort_keys=True))
        with open(target, "w", encoding="utf-8") as f:
            f.write("\n".join(lines) + "\n")
        with open(os.path.join(args.crates, stem + ".crate"), "rb") as source, open(os.path.join(args.out, "crates", stem + ".crate"), "wb") as dest:
            dest.write(source.read())


def request(url, method, headers, data=None):
    req = urllib.request.Request(url, data=data, method=method, headers=headers)
    try:
        with urllib.request.urlopen(req, timeout=900) as response:
            return response.status, response.read()
    except urllib.error.HTTPError as error:
        return error.code, error.read()
    except (urllib.error.URLError, OSError) as error:
        return 0, str(error).encode()


def publish(args):
    headers = read_headers(args.header_file)
    headers["Content-Type"] = "application/octet-stream"
    failed = False
    for stem in crate_files(args.crates):
        if args.only and stem != args.only:
            continue
        entry = read_index_line(args.crates, stem)
        with open(os.path.join(args.crates, stem + ".publish"), "rb") as f:
            body = f.read()
        status, answer = request(args.api.rstrip("/") + "/api/v1/crates/new", "PUT", headers, body)
        if status in (200, 201):
            result = "published"
        elif status == 409 or ( status == 400 and b"exist" in answer.lower() ):
            result = "exists"
        else:
            result = "failed"
            failed = True
            print("ci_cargo_tools: %s: HTTP %d: %s" % (stem, status, answer[:300].decode(errors="replace")), file=sys.stderr)
        print("%s\t%s\t%s" % (entry["name"], entry["vers"], result))
    sys.exit(1 if failed else 0)


def read_remote_index(index, header_file, name):
    """The entries of a crate in the index of a registry: None when it has no such crate, False when it cannot be read"""
    status, answer = request(index.rstrip("/") + "/" + index_path(name), "GET", read_headers(header_file))
    if status == 404:
        return None
    if status != 200:
        return False
    try:
        return [json.loads(line) for line in answer.decode(errors="replace").splitlines() if line.strip()]
    except ValueError:
        return False


def have(args):
    entries = read_remote_index(args.index, args.header_file, args.name)
    if entries is False:
        sys.exit(2)
    sys.exit(0 if entries and any(e.get("vers") == args.version for e in entries) else 1)


def write_set(args):
    entries = {}
    for stem in crate_files(args.crates):
        entry = read_index_line(args.crates, stem)
        entries[(entry["name"], entry["vers"])] = entry
    lines = ['<?xml version="1.0" encoding="UTF-8"?>',
             "<PackageSet Snapshot=%s SourceRevision=%s Feed=\"cargo\">" % (quoteattr(args.snapshot), quoteattr(args.revision))]
    missing = []
    with open(args.packages, encoding="utf-8") as f:
        rows = sorted({tuple(line.rstrip("\n").split("\t")) for line in f if line.strip()})
    for crate, version, module, tool in rows:
        entry = entries.get((crate, version))
        if entry is None and args.index:
            found = read_remote_index(args.index, args.header_file, crate) or []
            entry = next((e for e in found if e.get("vers") == version), None)
        if entry is None:
            missing.append("%s %s" % (crate, version))
            continue
        depends = ";".join(sorted(d["name"] for d in entry["deps"]))
        attributes = [("Name", crate), ("Version", version), ("Location", "%s/%s" % (crate, version)),
                      ("Checksum", "sha256:" + entry["cksum"]), ("Modules", module), ("Depends", depends), ("Provides", "")]
        if tool == "true":
            attributes.append(("Tool", "true"))
        lines.append("  <Package %s />" % " ".join("%s=%s" % (k, quoteattr(v)) for k, v in attributes))
    if missing:
        sys.exit("ci_cargo_tools: no index entry for: %s" % ", ".join(missing))
    lines.append("</PackageSet>")
    with open(args.out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    crate = commands.add_parser("crate")
    for name in ("tree", "name", "version", "module", "kind", "out"):
        crate.add_argument("--" + name, required=True)
    for name in ("requires", "description", "revision", "lib-names"):
        crate.add_argument("--" + name)
    registry = commands.add_parser("registry")
    for name in ("crates", "out", "dl"):
        registry.add_argument("--" + name, required=True)
    pub = commands.add_parser("publish")
    pub.add_argument("--crates", required=True)
    pub.add_argument("--api", required=True)
    pub.add_argument("--header-file")
    pub.add_argument("--only")
    check = commands.add_parser("have")
    for name in ("index", "name", "version"):
        check.add_argument("--" + name, required=True)
    check.add_argument("--header-file")
    writer = commands.add_parser("write-set")
    for name in ("crates", "packages", "snapshot", "revision", "out"):
        writer.add_argument("--" + name, required=True)
    writer.add_argument("--index")
    writer.add_argument("--header-file")
    args = parser.parse_args()
    {"crate": make_crate, "registry": write_registry, "publish": publish, "have": have, "write-set": write_set}[args.command](args)


if __name__ == "__main__":
    main()
