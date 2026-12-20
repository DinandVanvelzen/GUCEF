#!/bin/bash
# ---------------------------------------------------------------------------
# Checks on the secrets.env of a service. Sourced by its lib.sh or create-sealed-secret.sh, not executed.
# ---------------------------------------------------------------------------

# Fails when secrets.env exists but this user cannot read and write it, for example after a run as root. Reading it
# would give empty values, and those would replace the credentials in use.
#   secrets_file_check <secrets.env>
secrets_file_check()
{
    [ -e "$1" ] || return 0
    [ -f "$1" ] && [ -r "$1" ] && [ -w "$1" ] && return 0
    echo "ERROR: $1 cannot be read and written by $(id -un) (owner: $(stat -c %U "$1" 2>/dev/null)). Nothing was changed." >&2
    echo "       Make it yours and run this again: sudo chown $(id -un): '$1'" >&2
    return 1
}

# Fails when one of the values is empty: an incomplete set never reaches the cluster.
#   secrets_require <function that prints a value of secrets.env> <key>...
secrets_require()
{
    local reader="$1" key missing=""
    shift
    for key in "$@"; do
        [ -n "$("${reader}" "${key}")" ] || missing="${missing} ${key}"
    done
    [ -z "${missing}" ] && return 0
    echo "ERROR: secrets.env has no value for:${missing}. The credentials in the cluster are left as they are." >&2
    return 1
}

# True when sealed-secret.yaml can be used as it is: readable, newer than secrets.env, and the Secret in the cluster has
# the values of secrets.env. Otherwise it has to be made again (also after a cluster rebuild, or a run that went wrong).
#   sealed_secret_current <sealed-secret.yaml> <secrets.env> <reader of secrets.env> <reader of the Secret> <key in the Secret>:<key in secrets.env>...
sealed_secret_current()
{
    local sealed="$1" secrets="$2" local_reader="$3" cluster_reader="$4" pair
    shift 4
    [ -r "${sealed}" ] && [ "${sealed}" -nt "${secrets}" ] || return 1
    for pair in "$@"; do
        [ "$("${cluster_reader}" "${pair%%:*}")" = "$("${local_reader}" "${pair#*:}")" ] || return 1
    done
}

# Makes way for the copy of secrets.env when this user cannot write the old one, for example left by a run as root: it
# is kept under another name.
#   secrets_copy_prepare <copy>
secrets_copy_prepare()
{
    [ -e "$1" ] && [ ! -w "$1" ] || return 0
    local kept="$1.$(date +%Y%m%d%H%M%S).old"
    mv "$1" "${kept}" && echo "NOTE: $1 could not be written (owner: $(stat -c %U "${kept}")); the old file is kept as ${kept}"
}
