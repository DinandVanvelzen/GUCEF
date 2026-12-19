#!/usr/bin/env python3
# Says which Debian packages executable targets consist of, and which version and interface each has, from Project.xml
# and the history of the repository. Nothing is compiled: ci_deb.sh compares the versions with what the package feed holds
# and builds only the targets that have a package the feed does not.
#
# Project.xml gives the modules of a target, and of each module its directory, what it links and the include directories
# it compiles against. The shared libraries, plugins and programs of a target are a package each; static libraries and
# source or header locations are part of the binaries that use them. Static libraries and header locations are listed as
# well: they have a -dev package only, which other builds compile against.
#
#   version    the last commit that changed something the binary is made of: the directory of the module, those of the
#              static libraries and source locations built into it, the headers in the include directories it compiles
#              against, the public headers of the modules it links, directly or not, and the paths given with --also.
#              A module nothing of which changed has the version it had, so it is not published again.
#   interface  a fingerprint of the public headers of the module and of the modules it links. A package depends on the
#              interface of the libraries it was compiled against, not on their version: a change of their sources alone
#              replaces only their packages. Because those headers are part of what the version is made of, a package that
#              needs another interface always has another version.
#
# It also says which tests gate a publication, and what a failed one holds back. The tests of a module are the
# executables of Project.xml named <module>_TestApp or <module>_<something>TestApp. A test of a module of a selected
# target runs when that module, or something it or the test depends on (linked, or loaded as a plugin), is about to be
# published; unrelated tests do not run. A failed test of a module holds back that module and every module that depends
# on it: a package or program is judged by its own tests and those of its dependencies, never by those of anything else.
#
# usage: ci_package_plan.py --repo DIR [--also PATH]... --target NAME[=SERVICE DIR]...
# Prints one line per module of each target, tab separated: target, module, version suffix <commit time>.g<commit>,
# interface, kind (program, library, static or headers). The program of the target comes first. SERVICE DIR holds files
# that go into the package of the program.
#
# usage: ci_package_plan.py --repo DIR --descriptor MODULE
# Prints the module definition of a module as Project.xml has it: the ModuleInfo.xml its -dev package carries, which
# describes the module to ProjectGenerator without the sources.
# Needs the whole history of the repository (not a shallow clone).
#
# usage: ci_package_plan.py --repo DIR --foreign
# Prints one line per module of the projects the project depends on (Project.xml <ProjectDependencies>), tab separated:
# module, interface. The interface is the one the package of the module provides: it is computed in the checkout of
# that project, found through PROJECT_ROOT_<NAME> or <NAME>_HOME, and is empty when the checkout has no git index.
# Nothing for a project without dependency projects.
#
# usage: ci_package_plan.py --repo DIR --tests --publish MODULE,... --target NAME...
# Prints one line per test target to run, tab separated: test target, the module it tests.
#
# usage: ci_package_plan.py --repo DIR --gate REPORT --publish MODULE,... --target NAME...
# REPORT is the report.json ci_cell.sh wrote for those tests; a test it does not list counts as failed. Prints one line
# per module of the targets that is held back, tab separated: module, the failed test targets that hold it back. A module
# that is not about to be published is listed too: a program that contains it is held back.
# Test targets are named CI_TARGET_PREFIX (default GUCEF_exe_) and the name of the test.
import argparse
import hashlib
import json
import os
import re
import subprocess
import sys
import xml.etree.ElementTree as ET

# the platform the packages are built for, and the platform keys of Project.xml that apply to a build of it
PACKAGE_PLATFORM = os.environ.get("CI_PACKAGE_PLATFORM") or "linux64"
PLATFORM_KEYS = {
    "linux64": {"all", "linux64", "linux", "unix", "posix"},
    "osx": {"all", "osx", "mac", "macos", "macosx", "unix", "posix"},
}
if PACKAGE_PLATFORM not in PLATFORM_KEYS:
    raise SystemExit("ci_package_plan: unknown CI_PACKAGE_PLATFORM " + PACKAGE_PLATFORM)
PLATFORMS = PLATFORM_KEYS[PACKAGE_PLATFORM]
PACKAGED = {"SharedLibrary", "Executable"}
# modules without a binary of their own which other builds compile against
DEVELOPMENT_ONLY = {"StaticLibrary": "static", "HeaderIncludeLocation": "headers"}
HEADERS = ("*.h", "*.hpp", "*.hh", "*.inl", "*.inc")


class Module:
    def __init__(self, name, directory):
        self.name = name
        self.directory = directory
        self.type = None
        self.dependencies = set()
        self.runtime_dependencies = set()
        self.logical_dependencies = set()
        self.public_includes = set()
        self.used_includes = set()
        self.source_directories = {directory}

    def add(self, element):
        """Merges the entry of one platform."""
        if element.get("Type") not in (None, "None"):
            self.type = element.get("Type")
        for group in ("Dependencies", "Linker"):
            self.dependencies.update(d.get("Name") for d in element.findall(group + "/*"))
        self.runtime_dependencies.update(d.get("Name") for d in element.findall("RuntimeDependencies/*"))
        self.logical_dependencies.update(d.get("Name") for d in element.findall("LogicalDependencies/*"))
        for includes in element.findall("Includes"):
            paths = {self.path(i.get("Path")) for i in includes.findall("Include")}
            if includes.get("Source") == "Self":
                self.public_includes |= paths
            elif includes.get("Source") == "Dependency":
                self.used_includes |= paths
        # files of the module that live outside its directory
        for directory in element.findall("Files/Dir"):
            path = self.path(directory.get("Path"))
            if path != self.directory and not path.startswith(self.directory + "/"):
                self.source_directories.add(path)

    def path(self, relative):
        """A path of Project.xml, relative to the module, as a path relative to the repository."""
        return os.path.normpath(os.path.join(self.directory, relative or "."))


def read_project(file_name):
    root = ET.parse(file_name).getroot()
    modules = {}
    for entry in root.findall("ModuleInfoEntry"):
        for element in entry.findall("Module"):
            name = element.get("Name")
            if name and element.get("Platform") in PLATFORMS:
                if name not in modules:
                    modules[name] = Module(name, entry.get("ProjRelRootDir"))
                modules[name].add(element)
    targets = {}
    for target in root.findall("Targets/Target"):
        main, names = None, set()
        for info in target.findall("PlatformTargetInfo"):
            if PLATFORMS.isdisjoint(info.get("Platform", "").split(";")):
                continue
            main = main or info.get("MainModuleName")
            names.update(n.text for n in info.findall("ModuleNames/ModuleName"))
        targets[target.get("name")] = (main, names)
    return modules, targets


def split_links(modules, name):
    """What a module links: the packaged modules, directly or not, and the modules built into its own binary."""
    linked, built_in = set(), set()
    # (module, whether it is reached without passing through another binary)
    wanted = [(d, True) for d in modules[name].dependencies]
    seen = set()
    while wanted:
        other, own = wanted.pop()
        if other not in modules or other == name or (other, own) in seen:
            continue
        seen.add((other, own))
        packaged = modules[other].type in PACKAGED
        if packaged:
            linked.add(other)
        elif own:
            built_in.add(other)
        wanted += [(d, own and not packaged) for d in modules[other].dependencies]
    return linked, built_in


def header_specs(directories):
    return {":(glob)%s/**/%s" % (d, pattern) for d in directories if d != "." for pattern in HEADERS}


def interface_of(modules, name, ls_files):
    """The fingerprint of the public headers of a module and of the modules it links, from 'git ls-files -s'."""
    linked, _ = split_links(modules, name)
    directories = set()
    for part in {name} | linked:
        directories |= modules[part].public_includes
    specs = header_specs(directories)
    listing = ls_files(sorted(specs)) if specs else ""
    return hashlib.sha256(listing.encode("utf-8")).hexdigest()[:10]


def project_root_variable(name):
    return "PROJECT_ROOT_" + re.sub("[^A-Z0-9]", "_", name.upper())


def print_foreign(repo):
    """The modules of the projects the project depends on, with the interfaces their packages provide."""
    dependencies = [d.get("Name") for d in ET.parse(os.path.join(repo, "Project.xml")).getroot().findall("ProjectDependencies/ProjectDependency")]
    for name in dependencies:
        variable = project_root_variable(name)
        root = os.environ.get(variable) or os.environ.get(variable[len("PROJECT_ROOT_"):] + "_HOME")
        if not root or not os.path.isfile(os.path.join(root, "Project.xml")):
            sys.exit("ci_package_plan: the root of the project %s is not known: set %s" % (name, variable))
        root = os.path.realpath(root)
        modules, _ = read_project(os.path.join(root, "Project.xml"))
        has_index = subprocess.run(("git", "-c", "safe.directory=*", "-C", root, "rev-parse", "--git-dir"),
                                   stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL).returncode == 0

        def ls_files(specs):
            return subprocess.run(("git", "-c", "safe.directory=*", "-C", root, "ls-files", "-s", "--") + tuple(specs),
                                  check=True, stdout=subprocess.PIPE).stdout.decode("utf-8", "replace")
        for module in sorted(modules):
            interface = interface_of(modules, module, ls_files) if has_index and modules[module].type in PACKAGED else ""
            print("%s\t%s" % (module, interface))


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--repo", required=True)
    parser.add_argument("--also", action="append", default=[])
    parser.add_argument("--target", action="append", default=[])
    parser.add_argument("--descriptor")
    parser.add_argument("--publish", default="")
    parser.add_argument("--foreign", action="store_true")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--tests", action="store_true")
    mode.add_argument("--gate")
    args = parser.parse_args()
    repo = os.path.realpath(args.repo)

    if args.descriptor:
        for entry in ET.parse(os.path.join(repo, "Project.xml")).getroot().findall("ModuleInfoEntry"):
            if any(m.get("Name") == args.descriptor for m in entry.findall("Module")):
                entry.attrib.pop("DefFileLastModified", None)
                entry.tail = "\n"
                print('<?xml version="1.0" encoding="UTF-8"?>')
                sys.stdout.write(ET.tostring(entry, encoding="unicode"))
                return
        sys.exit("ci_package_plan: Project.xml has no module %s" % args.descriptor)
    if args.foreign:
        print_foreign(repo)
        return
    if not args.target:
        parser.error("--target is required")

    def git(*command):
        return subprocess.run(("git", "-c", "safe.directory=*", "-C", repo) + command, check=True,
                              stdout=subprocess.PIPE).stdout.decode("utf-8", "replace")

    gating = args.tests or args.gate
    if not gating and git("rev-parse", "--is-shallow-repository").strip() == "true":
        sys.exit("ci_package_plan: the checkout is shallow: versions need the whole history (fetch-depth: 0)")

    modules, targets = read_project(os.path.join(repo, "Project.xml"))

    def split(name):
        return split_links(modules, name)

    needed = {}

    def needs(name):
        """The packaged modules a module needs to run, directly or not: those it links and its plugins."""
        if name not in needed:
            found, wanted, seen = set(), [name], set()
            while wanted:
                current = wanted.pop()
                if current in seen or current not in modules:
                    continue
                seen.add(current)
                linked, built_in = split(current)
                others = linked | modules[current].runtime_dependencies
                for part in built_in:
                    others |= modules[part].runtime_dependencies
                others = {o for o in others if o in modules and modules[o].type in PACKAGED}
                found |= others
                wanted += others
            needed[name] = found - {name}
        return needed[name]

    def packages_of(target):
        program, names = targets[target]
        return {n for n in names | {program} if n in modules and modules[n].type in PACKAGED}

    def select_tests(candidates, publish):
        """{test target: the module it tests}, for the tests of candidate modules that publishing can affect"""
        found = {}
        for name, module in modules.items():
            if module.type != "Executable" or not re.search(r"_[A-Za-z0-9]*TestApp$", name):
                continue
            # the module the test is named after: the longest name in front of one of its underscores
            parts = name.split("_")
            owners = ["_".join(parts[:i]) for i in range(len(parts) - 1, 0, -1)]
            owner = next((o for o in owners if o in modules and modules[o].type in PACKAGED), None)
            test_target = os.environ.get("CI_TARGET_PREFIX") or "GUCEF_exe_"
            test_target += name
            if owner not in candidates or test_target not in targets:
                continue
            if not os.path.isdir(os.path.join(repo, "projects/CI/targets", PACKAGE_PLATFORM, test_target)):
                continue
            if (needs(name) | needs(owner) | {owner}) & publish:
                found[test_target] = owner
        return found

    if gating:
        publish = {n for n in args.publish.split(",") if n in modules}
        candidates = set()
        for target in (t.partition("=")[0] for t in args.target):
            if target in targets:
                candidates |= packages_of(target)
        tests = select_tests(candidates, publish)
        if args.tests:
            for test_target in sorted(tests):
                print("%s\t%s" % (test_target, tests[test_target]))
            return
        # a test target passed when its own product did, or when its test application passed in a product that built
        # several of them (CELL_PRODUCT_TARGETS of ci_cell.sh)
        passed = set()
        prefix = os.environ.get("CI_TARGET_PREFIX") or "GUCEF_exe_"
        try:
            with open(args.gate, encoding="utf-8") as f:
                for product in json.load(f)["products"]:
                    bad = any(t.get("status") in ("failed", "timeout") or t.get("failedCases")
                              for t in product.get("tests", []))
                    if product.get("status") == "ok" and not bad:
                        passed.add(product.get("name"))
                    for t in product.get("tests", []):
                        app = t.get("name", "")
                        if app.endswith("_d"):
                            app = app[:-2]
                        if t.get("status") == "ok" and not t.get("failedCases"):
                            passed.add(prefix + app)
        except (OSError, ValueError, KeyError) as e:
            print("ci_package_plan: no usable test report, every test counts as failed: %s" % e, file=sys.stderr)
        failed = {}
        for test_target, owner in tests.items():
            if test_target not in passed:
                failed.setdefault(owner, set()).add(test_target)
        for name in sorted(candidates | publish):
            reasons = set()
            for part in (needs(name) | {name}) & set(failed):
                reasons |= failed[part]
            if reasons:
                print("%s\t%s" % (name, ",".join(sorted(reasons))))
        return

    def public_headers(names):
        directories = set()
        for name in names:
            directories |= modules[name].public_includes
        return header_specs(directories)

    def version_of(inputs):
        found = git("log", "-1", "--format=%ct %H", "--", *sorted(inputs)).split()
        return "%s.g%s" % (found[0], found[1][:12]) if found else None

    known = {}

    def describe(name):
        if name not in known:
            linked, built_in = split(name)
            inputs = set(args.also)
            for part in {name} | built_in:
                inputs |= modules[part].source_directories
                inputs |= header_specs(modules[part].used_includes)
            inputs |= public_headers(linked)
            known[name] = (inputs, interface_of(modules, name, lambda specs: git("ls-files", "-s", "--", *specs)))
        return known[name]

    for argument in args.target:
        target, _, service = argument.partition("=")
        # a target that cannot be planned is left out, the others are not affected
        if target not in targets:
            print("ci_package_plan: Project.xml has no target %s for this platform" % target, file=sys.stderr)
            continue
        program, names = targets[target]
        if program not in modules:
            print("ci_package_plan: Project.xml names no main module for %s" % target, file=sys.stderr)
            continue
        packaged = sorted(n for n in names if n in modules and modules[n].type in PACKAGED and n != program)
        # the static libraries and header locations the modules of the target compile against
        development, wanted, seen = set(), [program] + packaged, set()
        while wanted:
            current = wanted.pop()
            if current in seen or current not in modules:
                continue
            seen.add(current)
            if modules[current].type in DEVELOPMENT_ONLY:
                development.add(current)
            wanted += modules[current].dependencies | modules[current].logical_dependencies

        lines = []
        for name in [program] + packaged + sorted(development):
            inputs, interface = describe(name)
            if name == program:
                kind = "program"
            else:
                kind = DEVELOPMENT_ONLY.get(modules[name].type) or ("program" if modules[name].type == "Executable" else "library")
            if name == program:
                inputs = inputs | {"projects/CMake/targets/" + target} | ({service} if service else set())
            version = version_of(inputs)
            if not version:
                print("ci_package_plan: %s: no commit touches the files of %s" % (target, name), file=sys.stderr)
                break
            lines.append("%s\t%s\t%s\t%s\t%s" % (target, name, version, interface, kind))
        else:
            print("\n".join(lines))


if __name__ == "__main__":
    main()
