#!/usr/bin/env python3
# The parts of ci_conan.sh that are easier in Python: what the Conan packages of a run are, in which order they are made,
# and what Conan reports about them.
#
# usage: ci_conan_tools.py prepare --repo DIR --plan FILE --out DIR --build-files-version V [--scratch-version V]
#   PLAN is the output of ci_package_plan.py. Writes OUT/versions.json ({module: version}, with gucef-cmake-dev), and prints
#   one line per module that becomes a Conan package, in the order of their dependencies, tab separated: module, package
#   name, version, kind (library, static or headers), the modules it requires. Programs are no packages. Fails when a
#   module requires a module that has no package in this run.
#
# usage: ci_conan_tools.py binary --json FILE --name PACKAGE
#   FILE is the output of 'conan graph info --format=json' or 'conan create --format=json'. Prints what Conan says of the
#   package: binary state (Cache, Download, Missing, ...), recipe revision, package id, package revision and the names of
#   the packages it depends on, tab separated.
import argparse
import ast
import json
import os
import sys

# the platform key of ModuleInfo.xml of the platform the packages are built for, see _platform_key() of the recipe
PLATFORM_KEY = os.environ.get("CI_PACKAGE_PLATFORM") or "linux64"
# the version of a package of the build files, see projects/CI/conan/gucef-cmake-dev
BUILD_FILES = "gucef-cmake-dev"


def conan_package_name(module):
    """The package name of a module, as ci_names.sh names the Debian package and the recipe names the Conan package"""
    name = module.lower().replace("_", "-")
    return name if name.startswith(("gucef", "gup")) else "gucef-" + name


def read_recipe(repo, module):
    """The class attributes of the generated recipe of a module that hold what it requires"""
    path = os.path.join(repo, "projects", "CMake", "modules", module, "conanfile.py")
    if not os.path.isfile(path):
        return None
    with open(path, encoding="utf-8") as f:
        tree = ast.parse(f.read())
    found = {}
    for node in ast.walk(tree):
        if isinstance(node, ast.ClassDef):
            for item in node.body:
                if isinstance(item, ast.Assign) and len(item.targets) == 1 and isinstance(item.targets[0], ast.Name) \
                        and item.targets[0].id in ("gucef_requires", "gucef_platform_requires", "gucef_support_requires"):
                    found[item.targets[0].id] = ast.literal_eval(item.value)
    return found


def prepare(args):
    modules = {}
    with open(args.plan, encoding="utf-8") as f:
        for line in f:
            fields = line.rstrip("\n").split("\t")
            if len(fields) < 5 or fields[4] == "program":
                continue
            _, module, suffix, _, kind = fields[:5]
            version = args.scratch_version or "0.1.0+" + suffix
            known = modules.get(module)
            if known and known[0] != version:
                sys.exit("ci_conan_tools: %s has two versions in one run: %s and %s" % (module, known[0], version))
            modules[module] = (version, kind)

    requires, problems = {}, []
    for module in modules:
        recipe = read_recipe(args.repo, module)
        if recipe is None:
            problems.append("%s has no conanfile.py in projects/CMake/modules (regenerate the project files)" % module)
            continue
        needed = set(recipe.get("gucef_requires", ()))
        needed |= set(recipe.get("gucef_platform_requires", {}).get(PLATFORM_KEY, ()))
        requires[module] = sorted(needed)
        for other in sorted(needed):
            if other not in modules:
                problems.append("%s requires %s, which no target of this run packages" % (module, other))
    if problems:
        sys.exit("ci_conan_tools: " + "; ".join(problems))

    versions = {module: version for module, (version, _) in modules.items()}
    versions[BUILD_FILES] = args.build_files_version
    os.makedirs(args.out, exist_ok=True)
    with open(os.path.join(args.out, "versions.json"), "w", encoding="utf-8") as f:
        json.dump(versions, f, indent=1, sort_keys=True)

    ordered, done = [], set()

    def visit(module, path=()):
        if module in done:
            return
        if module in path:
            sys.exit("ci_conan_tools: modules require each other: %s" % " -> ".join(path + (module,)))
        for other in requires[module]:
            visit(other, path + (module,))
        done.add(module)
        ordered.append(module)

    for module in sorted(modules):
        visit(module)
    for module in ordered:
        version, kind = modules[module]
        print("\t".join((module, conan_package_name(module), version, kind, ",".join(requires[module]))))


def binary(args):
    with open(args.json, encoding="utf-8") as f:
        graph = json.load(f)["graph"]["nodes"]
    for node in graph.values():
        ref = node.get("ref") or ""
        if ref.split("/")[0] != args.name:
            continue
        names = []
        for key in node.get("dependencies", {}):
            ref = (graph.get(key) or {}).get("ref") or ""
            if ref and ref.split("/")[0] not in names:
                names.append(ref.split("/")[0])
        print("\t".join((node.get("binary") or "", node.get("rrev") or "", node.get("package_id") or "", node.get("prev") or "",
                         ",".join(names))))
        return
    sys.exit(1)


def main():
    parser = argparse.ArgumentParser()
    commands = parser.add_subparsers(dest="command", required=True)
    prep = commands.add_parser("prepare")
    for name in ("repo", "plan", "out", "build-files-version"):
        prep.add_argument("--" + name, required=True)
    prep.add_argument("--scratch-version", default="")
    result = commands.add_parser("binary")
    result.add_argument("--json", required=True)
    result.add_argument("--name", required=True)
    args = parser.parse_args()
    if args.command == "prepare":
        prepare(args)
    else:
        binary(args)


if __name__ == "__main__":
    main()
