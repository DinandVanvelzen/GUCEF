#!/usr/bin/env python3
"""
GUCEF pre-commit style and memory-management check script.

Checks enforced on GUCEF C/C++ files under platform/, plugins/, tools/, apps/, common/:
  1. raw-new-delete             - raw C++ `new` / `delete` (use switchable memory management)
  2. raw-c-alloc                - raw malloc/calloc/realloc/free in C++ files
  3. gucef-new-delete           - GUCEF_NEW / GUCEF_DELETE outside Clone() and allowed files
  4. std-container-no-allocator - std:: containers/strings/streams missing gucef_allocator
  5. member-naming-m-prefix     - non-static data members of `class C*` missing `m_`
  6. local-unattached-function  - anonymous `namespace {` blocks and file-local static funcs in .cpp
  7. no-arbitrary-struct        - C++ `struct` definitions outside c_api/extern "C" and traits

Opt-in justification comments (same line or immediately preceding comment line):
  // GUCEF_ALLOC_JUSTIFIED: <reason>
  // GUCEF_LOCAL_HELPER_JUSTIFIED: <reason>
  // GUCEF_STL_INTEROP_JUSTIFIED: <reason>
  // GUCEF_STRUCT_JUSTIFIED: <reason>
"""

import argparse
import os
import re
import subprocess
import sys
from typing import Dict, List, Optional, Set, Tuple

GUCEF_ROOT_PREFIXES = ("platform/", "plugins/", "tools/", "apps/", "common/")
CPP_HEADER_EXTS = (".h", ".hpp", ".hxx")
CPP_SOURCE_EXTS = (".cpp", ".cc", ".cxx")
CPP_EXTS = CPP_HEADER_EXTS + CPP_SOURCE_EXTS

RAW_NEW_SKIP_FILES = (
    "common/include/gucef_dynnewon.h",
    "common/include/gucef_dynnewoff.h",
    "common/include/gucef_allocator.h",
    "common/include/gucef_cpp.h",
)

STL_SKIP_FILES = (
    "common/include/gucef_stl.h",
    "common/include/gucef_allocator.h",
)

ALLOC_ALLOWED_SUBSTRINGS = (
    "common/include/gucef_dynnew",
    "common/include/gucef_allocator",
    "MemoryManager",
    "MemoryLeakFinder",
    "CDynamicBuffer",
    "CVariant.",
    "gucefCORE_CVariant.",
    "CAsciiString",
    "CUtf8String",
    "CUtf16String",
    "CUtf32String",
    "CTBasicSharedPtr",
    "CTSharedPtr",
    "CTFactory",
    "CTAbstractFactory",
    "CTCloneableObj",
)

RE_RAW_NEW = re.compile(r"(?<!GUCEF_)(?<!::)\bnew\s+(?!\()[A-Za-z_:]")
RE_RAW_DELETE = re.compile(r"(?<!GUCEF_)\bdelete\s*(?:\[\])?\s*[A-Za-z_*(\[]")
RE_RAW_C_ALLOC = re.compile(r"(?<!\.)(?<!->)(?<!_)\b(malloc|calloc|realloc|free)\s*\(")
RE_GUCEF_NEW_DEL = re.compile(r"\b(GUCEF_NEW|GUCEF_DELETE|GUCEF_DELETE_ARRAY)\b")
RE_CLONE_NEW = re.compile(r"\breturn\s+GUCEF_NEW\s+[A-Za-z_][\w:<>]*\s*\(\s*\*\s*this\s*\)\s*;")
RE_STD_NO_ALLOC = re.compile(
    r"\bstd::(vector|map|set|list|deque|unordered_map|unordered_set|multimap|multiset|string|wstring|istringstream|ostringstream|stringstream)\b"
)
RE_ANON_NS = re.compile(r"^\s*namespace\s*\{")
RE_CLASS_DECL = re.compile(r"^class\s+(?:[A-Z0-9_]+\s+)*(C[A-Z]\w*)\b")
RE_STRUCT_DECL = re.compile(r"^struct\b")
RE_ACCESS = re.compile(r"^(public|protected|private)\s*:")
RE_MEMBER_IGNORE_PREFIX = re.compile(
    r"^(typedef|friend|using|static|enum|class|struct|union|return|delete|template|namespace|extern|GUCEF_)\b"
)
RE_MEMBER_VAR = re.compile(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*(?::\s*\d+\s*)?;\s*$")
IGNORED_MEMBER_NAMES = {
    "void",
    "const",
    "override",
    "default",
    "delete",
    "final",
    "GUCEF_VIRTUAL_OVERRIDE",
    "GUCEF_NOEXCEPT",
    "GUCEF_DELETED_MEMBER",
    "GUCEF_TRACE",
    "GUCEF_NOTHROW",
}
RE_FUNC_SKIP_NAMES = {"if", "for", "while", "switch", "catch", "return", "sizeof"}
RE_STRUCT_DEF = re.compile(r"^\s*(?:typedef\s+)?struct\s+(?:[A-Z0-9_]+\s+)*([A-Za-z_]\w*)\b")
IGNORED_STRUCT_NAMES = {"hash", "rebind", "is_transparent", "equal_to", "less"}


def run_git(repo: str, args: List[str]) -> str:
    cmd = ["git", "-C", repo] + args
    proc = subprocess.run(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors="replace")
    if proc.returncode != 0:
        raise RuntimeError(f"git command failed ({' '.join(cmd)}): {proc.stderr.strip()}")
    return proc.stdout


def get_repo_root(explicit_repo: Optional[str]) -> str:
    if explicit_repo:
        return os.path.abspath(explicit_repo)
    proc = subprocess.run(
        ["git", "rev-parse", "--show-toplevel"],
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
        text=True,
        errors="replace",
    )
    if proc.returncode == 0 and proc.stdout.strip():
        return os.path.abspath(proc.stdout.strip())
    return os.getcwd()


def normalize_rel_path(path: str, repo: str) -> str:
    if os.path.isabs(path):
        rel = os.path.relpath(path, repo)
    else:
        rel = path
    return rel.replace("\\", "/").lstrip("./")


def is_in_scope(rel_path: str) -> bool:
    return rel_path.startswith(GUCEF_ROOT_PREFIXES) and rel_path.endswith(CPP_EXTS)


def is_alloc_allowed_file(rel_path: str) -> bool:
    return any(tok in rel_path for tok in ALLOC_ALLOWED_SUBSTRINGS)


def parse_diff_added_lines(diff_text: str) -> Dict[str, Set[int]]:
    added: Dict[str, Set[int]] = {}
    cur_file: Optional[str] = None
    cur_line = 0
    re_hunk = re.compile(r"^@@ -\d+(?:,\d+)? \+(\d+)(?:,\d+)? @@")
    for line in diff_text.splitlines():
        if line.startswith("+++ b/"):
            cur_file = line[6:].strip()
            added.setdefault(cur_file, set())
        elif line.startswith("+++ /dev/null"):
            cur_file = None
        elif line.startswith("@@ "):
            m = re_hunk.match(line)
            if m:
                cur_line = int(m.group(1))
        elif cur_file is not None:
            if line.startswith("+") and not line.startswith("+++"):
                added[cur_file].add(cur_line)
                cur_line += 1
            elif line.startswith(" "):
                cur_line += 1
    return added


def strip_comments_and_strings(lines: List[str]) -> List[str]:
    """Strip C/C++ comments and string/char literals while preserving line count and structure."""
    out: List[str] = []
    in_block_comment = False
    for line in lines:
        res = []
        i = 0
        n = len(line)
        while i < n:
            if in_block_comment:
                end = line.find("*/", i)
                if end == -1:
                    break
                in_block_comment = False
                res.append(" ")
                i = end + 2
                continue
            ch = line[i]
            nxt = line[i + 1] if i + 1 < n else ""
            if ch == "/" and nxt == "/":
                break
            if ch == "/" and nxt == "*":
                in_block_comment = True
                res.append(" ")
                i += 2
                continue
            if ch == '"':
                res.append('""')
                i += 1
                while i < n:
                    if line[i] == "\\":
                        i += 2
                        continue
                    if line[i] == '"':
                        i += 1
                        break
                    i += 1
                continue
            if ch == "'":
                res.append("''")
                i += 1
                while i < n:
                    if line[i] == "\\":
                        i += 2
                        continue
                    if line[i] == "'":
                        i += 1
                        break
                    i += 1
                continue
            res.append(ch)
            i += 1
        out.append("".join(res))
    return out


def has_justification(raw_lines: List[str], line_idx: int, marker: str) -> bool:
    if marker in raw_lines[line_idx]:
        return True
    # Check up to 2 preceding comment/blank lines
    for back in (1, 2):
        prev_idx = line_idx - back
        if prev_idx < 0:
            break
        prev = raw_lines[prev_idx].strip()
        if marker in prev:
            return True
        if prev and not (prev.startswith("//") or prev.startswith("/*") or prev.startswith("*")):
            break
    return False


def check_member_naming(
    rel_path: str,
    raw_lines: List[str],
    code_lines: List[str],
    allowed_lines: Optional[Set[int]],
) -> List[Tuple[str, int, str, str]]:
    """
    Track class vs struct scopes and flag non-static data members of `class C*`
    missing the `m_` prefix.
    """
    violations: List[Tuple[str, int, str, str]] = []
    # Each entry: (kind, name_or_empty, body_depth, is_checked_class, pending_open)
    scopes: List[List[object]] = []
    brace_depth = 0
    in_extern_c = False
    extern_c_depth = -1

    for idx, code in enumerate(code_lines):
        lineno = idx + 1
        st = code.strip()
        if not st or st.startswith("#"):
            # Still ignore preprocessor lines
            continue

        # Handle closing braces/open braces carefully while checking class/struct headers
        opens = code.count("{")
        closes = code.count("}")

        # Determine if we are currently directly at the top level of a checked `class C*`
        active_class_name: Optional[str] = None
        if scopes:
            top_kind, top_name, top_depth, top_checked, top_pending = scopes[-1]
            if not top_pending and brace_depth == top_depth and top_checked and top_kind == "class":
                active_class_name = str(top_name)

        # Track extern "C"
        if re.match(r'^extern\s+""\s*\{?$', st):
            if "{" in st:
                in_extern_c = True
                extern_c_depth = brace_depth + 1

        # Detect member variable inside active checked class BEFORE pushing/popping for this line
        if active_class_name and opens == 0 and closes == 0:
            if not RE_ACCESS.match(st) and st.endswith(";") and "(" not in st and "=" not in st:
                if not RE_MEMBER_IGNORE_PREFIX.match(st):
                    # Skip lines that are just a macro call or type/declaration keyword
                    m_var = RE_MEMBER_VAR.search(st)
                    if m_var:
                        var_name = m_var.group(1)
                        # Must have at least a type token before the identifier
                        prefix = st[: m_var.start(1)].strip()
                        if prefix and var_name not in IGNORED_MEMBER_NAMES and not var_name.startswith("m_"):
                            if allowed_lines is None or lineno in allowed_lines:
                                violations.append(
                                    (
                                        "member-naming-m-prefix",
                                        lineno,
                                        rel_path,
                                        f"class {active_class_name} member '{var_name}' must start with 'm_'",
                                    )
                                )

        # Detect class / struct declarations starting on this line
        m_cls = RE_CLASS_DECL.match(st)
        m_str = RE_STRUCT_DECL.match(st) if not m_cls else None
        if m_cls and not st.endswith(";"):
            # Check if it's a forward decl or template/body
            # Only treat as definition if '{' appears on this line or next non-empty line before ';'
            if "{" in code:
                scopes.append(["class", m_cls.group(1), brace_depth + 1, True, False])
            else:
                # Could be multi-line base class list
                is_def = False
                for look in range(idx + 1, min(idx + 12, len(code_lines))):
                    ls = code_lines[look].strip()
                    if not ls or ls.startswith("#"):
                        continue
                    if "{" in ls:
                        is_def = True
                        break
                    if ";" in ls:
                        break
                if is_def:
                    scopes.append(["class", m_cls.group(1), brace_depth, True, True])
        elif m_str and not st.endswith(";"):
            if "{" in code:
                scopes.append(["struct", "", brace_depth + 1, False, False])
            else:
                is_def = False
                for look in range(idx + 1, min(idx + 6, len(code_lines))):
                    ls = code_lines[look].strip()
                    if not ls or ls.startswith("#"):
                        continue
                    if "{" in ls:
                        is_def = True
                        break
                    if ";" in ls:
                        break
                if is_def:
                    scopes.append(["struct", "", brace_depth, False, True])
        elif scopes and scopes[-1][4] and opens > 0:
            # First '{' after multi-line class/struct header
            scopes[-1][2] = brace_depth + 1
            scopes[-1][4] = False

        brace_depth += opens - closes

        while scopes and not scopes[-1][4] and brace_depth < int(scopes[-1][2]):
            scopes.pop()
        if in_extern_c and brace_depth < extern_c_depth:
            in_extern_c = False
            extern_c_depth = -1

    return violations


def check_local_functions(
    rel_path: str,
    raw_lines: List[str],
    code_lines: List[str],
    allowed_lines: Optional[Set[int]],
) -> List[Tuple[str, int, str, str]]:
    """Flag anonymous `namespace {` blocks and file-scope `static` free functions in .cpp files."""
    violations: List[Tuple[str, int, str, str]] = []
    brace_depth = 0
    in_extern_c = False
    extern_c_depth = -1

    for idx, code in enumerate(code_lines):
        lineno = idx + 1
        st = code.strip()
        if not st or st.startswith("#"):
            continue

        if re.match(r'^extern\s+""\s*\{?$', st):
            if "{" in st:
                in_extern_c = True
                extern_c_depth = brace_depth + 1

        # Anonymous namespace
        if RE_ANON_NS.match(code):
            if (allowed_lines is None or lineno in allowed_lines) and not has_justification(
                raw_lines, idx, "GUCEF_LOCAL_HELPER_JUSTIFIED:"
            ):
                violations.append(
                    (
                        "local-unattached-function",
                        lineno,
                        rel_path,
                        "anonymous namespace block is disallowed; move logic onto owning class or annotate with // GUCEF_LOCAL_HELPER_JUSTIFIED: <reason>",
                    )
                )

        # File-scope static free functions (outside extern "C" and outside function bodies/classes)
        # In GUCEF files, top-level functions are at brace_depth 0 (global) or 1/2 (inside namespace GUCEF / MODULE)
        if not in_extern_c and brace_depth <= 2:
            # Pattern A (GUCEF multi-line style): `static ReturnType` followed by `FuncName(`
            if (
                re.match(r"^static\s+", st)
                and "(" not in st
                and ";" not in st
                and "=" not in st
                and not re.match(r"^static\s+(struct|class|enum|template)\b", st)
                and idx + 1 < len(code_lines)
            ):
                nxt = code_lines[idx + 1].strip()
                m2 = re.match(r"^([A-Za-z_]\w*)\s*\(", nxt)
                if m2 and "::" not in nxt and m2.group(1) not in RE_FUNC_SKIP_NAMES:
                    # Confirm it is a definition (has '{' before ';')
                    look = "\n".join(code_lines[idx + 1 : min(idx + 8, len(code_lines))])
                    if "{" in look and (";" not in look.split("{", 1)[0]):
                        if (allowed_lines is None or lineno in allowed_lines) and not has_justification(
                            raw_lines, idx, "GUCEF_LOCAL_HELPER_JUSTIFIED:"
                        ):
                            violations.append(
                                (
                                    "local-unattached-function",
                                    lineno,
                                    rel_path,
                                    f"file-local static function '{m2.group(1)}' is disallowed; move onto owning class or annotate with // GUCEF_LOCAL_HELPER_JUSTIFIED: <reason>",
                                )
                            )
            # Pattern B (single-line style): `static ReturnType FuncName(`
            elif re.match(r"^static\s+[^;=]+\s+([A-Za-z_]\w*)\s*\(", st) and "::" not in st:
                m2 = re.match(r"^static\s+[^;=]+\s+([A-Za-z_]\w*)\s*\(", st)
                if m2 and m2.group(1) not in RE_FUNC_SKIP_NAMES:
                    look = "\n".join(code_lines[idx : min(idx + 6, len(code_lines))])
                    if "{" in look and (";" not in look.split("{", 1)[0]):
                        if (allowed_lines is None or lineno in allowed_lines) and not has_justification(
                            raw_lines, idx, "GUCEF_LOCAL_HELPER_JUSTIFIED:"
                        ):
                            violations.append(
                                (
                                    "local-unattached-function",
                                    lineno,
                                    rel_path,
                                    f"file-local static function '{m2.group(1)}' is disallowed; move onto owning class or annotate with // GUCEF_LOCAL_HELPER_JUSTIFIED: <reason>",
                                )
                            )

        brace_depth += code.count("{") - code.count("}")
        if in_extern_c and brace_depth < extern_c_depth:
            in_extern_c = False
            extern_c_depth = -1

    return violations


def check_arbitrary_structs(
    rel_path: str,
    raw_lines: List[str],
    code_lines: List[str],
    allowed_lines: Optional[Set[int]],
) -> List[Tuple[str, int, str, str]]:
    """Flag C++ `struct` definitions outside c_api headers, extern "C" blocks, and STL traits."""
    if "/c_api/" in rel_path:
        return []
    violations: List[Tuple[str, int, str, str]] = []
    brace_depth = 0
    in_extern_c = False
    extern_c_depth = -1

    for idx, code in enumerate(code_lines):
        lineno = idx + 1
        st = code.strip()
        if not st or st.startswith("#"):
            continue

        if re.match(r'^extern\s+""\s*\{?$', st) and "{" in st:
            in_extern_c = True
            extern_c_depth = brace_depth + 1

        if not in_extern_c:
            m = RE_STRUCT_DEF.match(st)
            if m and not st.endswith(";"):
                struct_name = m.group(1)
                if struct_name not in IGNORED_STRUCT_NAMES:
                    is_def = "{" in code
                    if not is_def:
                        for look in range(idx + 1, min(idx + 6, len(code_lines))):
                            ls = code_lines[look].strip()
                            if not ls or ls.startswith("#"):
                                continue
                            if "{" in ls:
                                is_def = True
                                break
                            if ";" in ls:
                                break
                    if is_def and (allowed_lines is None or lineno in allowed_lines):
                        if not has_justification(raw_lines, idx, "GUCEF_STRUCT_JUSTIFIED:"):
                            violations.append(
                                (
                                    "no-arbitrary-struct",
                                    lineno,
                                    rel_path,
                                    f"use a class with a constructor instead of struct '{struct_name}'; struct is only allowed at C boundaries or for simple std::pair-like paperclips (annotate // GUCEF_STRUCT_JUSTIFIED: <reason>)",
                                )
                            )

        brace_depth += code.count("{") - code.count("}")
        if in_extern_c and brace_depth < extern_c_depth:
            in_extern_c = False
            extern_c_depth = -1

    return violations


def check_file(
    repo: str,
    rel_path: str,
    allowed_lines: Optional[Set[int]],
) -> List[Tuple[str, int, str, str]]:
    full_path = os.path.join(repo, rel_path)
    if not os.path.isfile(full_path):
        return []
    try:
        with open(full_path, "r", encoding="utf-8", errors="replace") as f:
            raw_lines = f.read().splitlines()
    except OSError:
        return []

    code_lines = strip_comments_and_strings(raw_lines)
    violations: List[Tuple[str, int, str, str]] = []

    is_header = rel_path.endswith(CPP_HEADER_EXTS)
    is_source = rel_path.endswith(CPP_SOURCE_EXTS)
    skip_raw_new = rel_path in RAW_NEW_SKIP_FILES
    skip_stl = rel_path in STL_SKIP_FILES
    alloc_allowed = is_alloc_allowed_file(rel_path)

    for idx, code in enumerate(code_lines):
        lineno = idx + 1
        if allowed_lines is not None and lineno not in allowed_lines:
            continue
        st = code.strip()
        if not st or st.startswith("#"):
            continue

        # 1. Raw C++ new / delete
        if not skip_raw_new:
            if RE_RAW_NEW.search(code) and "operator new" not in code and "placement_new" not in code:
                violations.append(
                    (
                        "raw-new-delete",
                        lineno,
                        rel_path,
                        f"raw `new` violates switchable memory management (use gucef_allocator / value member / GUCEF_NEW if justified): {raw_lines[idx].strip()[:100]}",
                    )
                )
            if RE_RAW_DELETE.search(code) and "operator delete" not in code and "= delete" not in code:
                violations.append(
                    (
                        "raw-new-delete",
                        lineno,
                        rel_path,
                        f"raw `delete` violates switchable memory management: {raw_lines[idx].strip()[:100]}",
                    )
                )

        # 2. Raw C malloc/calloc/realloc/free in C++ files
        if not alloc_allowed and RE_RAW_C_ALLOC.search(code) and "GUCEF_" not in code and "mem_free" not in code:
            if not has_justification(raw_lines, idx, "GUCEF_ALLOC_JUSTIFIED:"):
                violations.append(
                    (
                        "raw-c-alloc",
                        lineno,
                        rel_path,
                        f"raw C heap allocation in C++ file (use CDynamicBuffer / gucef_allocator or annotate // GUCEF_ALLOC_JUSTIFIED:): {raw_lines[idx].strip()[:100]}",
                    )
                )

        # 3. GUCEF_NEW / GUCEF_DELETE outside Clone() and allowed memory/string files
        if not alloc_allowed and RE_GUCEF_NEW_DEL.search(code):
            if not RE_CLONE_NEW.search(code) and not has_justification(raw_lines, idx, "GUCEF_ALLOC_JUSTIFIED:"):
                violations.append(
                    (
                        "gucef-new-delete",
                        lineno,
                        rel_path,
                        "avoid heap allocations; prefer value members, LinkTo(), or gucef_allocator (or annotate // GUCEF_ALLOC_JUSTIFIED: <reason>)",
                    )
                )

        # 4. std:: containers / strings / streams without gucef_allocator
        if not skip_stl and RE_STD_NO_ALLOC.search(code) and "gucef_allocator" not in code:
            if not has_justification(raw_lines, idx, "GUCEF_STL_INTEROP_JUSTIFIED:"):
                violations.append(
                    (
                        "std-container-no-allocator",
                        lineno,
                        rel_path,
                        "use GUCEF:: container aliases / CORE::CString / gucef_allocator (or annotate // GUCEF_STL_INTEROP_JUSTIFIED: <reason>)",
                    )
                )

    # 5. Missing m_ prefix on `class C*` data members
    if is_header:
        violations.extend(check_member_naming(rel_path, raw_lines, code_lines, allowed_lines))

    # 6. Local unattached functions / anonymous namespaces in .cpp files
    if is_source:
        violations.extend(check_local_functions(rel_path, raw_lines, code_lines, allowed_lines))

    # 7. Arbitrary C++ struct definitions (prefer class with constructor)
    violations.extend(check_arbitrary_structs(rel_path, raw_lines, code_lines, allowed_lines))

    return violations


def main() -> int:
    parser = argparse.ArgumentParser(description="GUCEF pre-commit style and memory-management checks.")
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--staged", action="store_true", help="Check staged git changes (default).")
    mode.add_argument("--files", nargs="+", help="Check the specified files in full.")
    mode.add_argument("--diff", metavar="REV_RANGE", help="Check added/modified lines in a git diff range.")
    parser.add_argument("--repo", help="Path to git repository root (defaults to git rev-parse --show-toplevel).")
    parser.add_argument("--warn-only", action="store_true", help="Print findings but exit 0.")
    args = parser.parse_args()

    repo = get_repo_root(args.repo)
    targets: Dict[str, Optional[Set[int]]] = {}

    if args.files:
        for p in args.files:
            rel = normalize_rel_path(p, repo)
            if is_in_scope(rel):
                targets[rel] = None
    elif args.diff:
        diff_text = run_git(repo, ["diff", "--unified=0", args.diff, "--", *GUCEF_ROOT_PREFIXES])
        for rel, lines in parse_diff_added_lines(diff_text).items():
            if is_in_scope(rel) and lines:
                targets[rel] = lines
    else:
        diff_text = run_git(repo, ["diff", "--cached", "--unified=0", "--", *GUCEF_ROOT_PREFIXES])
        for rel, lines in parse_diff_added_lines(diff_text).items():
            if is_in_scope(rel) and lines:
                targets[rel] = lines

    all_violations: List[Tuple[str, int, str, str]] = []
    for rel in sorted(targets.keys()):
        all_violations.extend(check_file(repo, rel, targets[rel]))

    if all_violations:
        for rule, lineno, rel, msg in all_violations:
            print(f"{rel}:{lineno}: [{rule}] {msg}")
        print(f"\nGUCEF pre-commit check: {len(all_violations)} violation(s) found.")
        return 0 if args.warn_only else 1

    print(f"GUCEF pre-commit check: OK ({len(targets)} file(s) checked).")
    return 0


if __name__ == "__main__":
    sys.exit(main())
