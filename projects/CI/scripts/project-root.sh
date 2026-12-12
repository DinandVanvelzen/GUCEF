#!/usr/bin/env bash
#
# Prints the root dir of a ProjectGenerator project, the dir that holds its Project.xml.
#
# usage: project-root.sh <project name> [<root of the calling project>]
#
# The lookup order is that of the generator param "projectDependencies" and of GUCEF_project_root() in
# projects/CMake/GUCEFBuildSetup.cmake:
#   1. the environment variable PROJECT_ROOT_<NAME>
#   2. the environment variable <NAME>_HOME
#   3. the dirs below the parent dir of the calling project, down to PROJECT_SEARCH_DEPTH (default 3), breadth first,
#      with a Project.xml of that name; two at the same depth are an error
#   4. the fetched packages: <packages dir>/*/share/*/Project.xml of that name, the packages dir being PACKAGES_DIR or
#      dependencies/external of the calling project
# <NAME> is the project name in upper case with every character outside [A-Z0-9] as '_'.
# The calling project defaults to the first dir up from the current dir that has a Project.xml.

set -euo pipefail

name="${1:-}"
if [ -z "$name" ]; then
    echo "usage: project-root.sh <project name> [<root of the calling project>]" >&2
    exit 2
fi

upper=$(printf '%s' "$name" | tr '[:lower:]' '[:upper:]' | sed 's/[^A-Z0-9]/_/g')
root_var="PROJECT_ROOT_${upper}"
home_var="${upper}_HOME"

if [ -n "${!root_var:-}" ]; then
    echo "${!root_var}"
    exit 0
fi
if [ -n "${!home_var:-}" ]; then
    echo "${!home_var}"
    exit 0
fi

# The name in a Project.xml, from the start of the file
project_xml_name() {
    head -c 4096 "$1" | tr '\n\r\t' '   ' | sed -n 's/.*<Project [^>]* Name="\([^"]*\)".*/\1/p' | head -n 1
}

caller_root="${2:-}"
if [ -z "$caller_root" ]; then
    dir=$(pwd)
    while [ "$dir" != "/" ] && [ ! -f "$dir/Project.xml" ]; do
        dir=$(dirname "$dir")
    done
    [ -f "$dir/Project.xml" ] && caller_root="$dir"
fi

if [ -n "$caller_root" ]; then
    caller_root=$(cd "$caller_root" && pwd)
    level=("$(dirname "$caller_root")")
    depth=1
    while [ "$depth" -le "${PROJECT_SEARCH_DEPTH:-3}" ]; do
        next=()
        for dir in "${level[@]}"; do
            while IFS= read -r -d '' child; do
                next+=("$child")
            done < <(find "$dir" -mindepth 1 -maxdepth 1 -type d ! -name '.*' -print0 2>/dev/null | sort -z)
        done
        matches=()
        for dir in "${next[@]}"; do
            if [ -f "$dir/Project.xml" ] && [ "$(project_xml_name "$dir/Project.xml")" = "$name" ]; then
                matches+=("$dir")
            fi
        done
        if [ "${#matches[@]}" -gt 1 ]; then
            echo "Project $name has a Project.xml in both ${matches[0]} and ${matches[1]}. Set $root_var to the one to use" >&2
            exit 1
        fi
        if [ "${#matches[@]}" -eq 1 ]; then
            echo "${matches[0]}"
            exit 0
        fi
        level=("${next[@]}")
        [ "${#level[@]}" -eq 0 ] && break
        depth=$((depth + 1))
    done
fi

packages_dir="${PACKAGES_DIR:-${caller_root:+$caller_root/dependencies/external}}"
if [ -n "$packages_dir" ] && [ -d "$packages_dir" ]; then
    for xml in "$packages_dir"/share/*/Project.xml "$packages_dir"/*/share/*/Project.xml; do
        if [ -f "$xml" ] && [ "$(project_xml_name "$xml")" = "$name" ]; then
            dirname "$xml"
            exit 0
        fi
    done
fi

echo "No root for project $name: set the environment variable $root_var (or $home_var) to its checkout (or fetch its packages)" >&2
exit 1
