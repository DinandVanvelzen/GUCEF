#!/bin/bash
# ---------------------------------------------------------------------------
# Provisioning of MCP agent profiles, sourced by cluster.sh (defines functions
# only). An application declares a profile with a ConfigMap labelled
# gucef.org/mcp-profile=true in its own namespace (see README.md, "Profiles of
# applications"). For every such ConfigMap:
#
#   - Secret gucef-mcp-profile-<name> of namespace gucef-mcp: upstream-token and
#     caller-token (made once, kept), the certificate and key of the Service,
#     the full profile.json
#   - Secret gucef-mcp-profile-<name> of the namespace of the application:
#     upstream-token, caller-token, tls.crt, tls.key, ca.crt, allowed-hosts,
#     mcp-urls
#   - /var/lib/gucef-mcp/profiles/<name>/ (profile.json, upstream-token,
#     caller-token) on the profile nodes only, copied by the DaemonSet
#     gucef-mcp-profiles. The profile nodes are those with the node label
#     MCP_PROFILES_NODE_LABEL ("key" or "key=value"; default the control-plane
#     nodes). The DaemonSet gucef-mcp-profiles-purge removes the directories
#     made by that copy from every other node, ephemeral ones included
#
# Both Secrets carry the label gucef.org/mcp-profile-managed=true; only Secrets
# with it are ever changed or removed. The data side is profiles.py.
#
# Needs from the caller: KUBECTL, NAMESPACE, WORK_DIR (with ca.crt, ca.key and
# mcp-nodes), and optionally CERT_DAYS, RENEW_SECONDS, MCP_PROFILES_NODE_LABEL
# and SYNC_IMAGE.
# ---------------------------------------------------------------------------

MCP_PROFILES_SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
MCP_PROFILES_MCPGATE="${MCP_PROFILES_MCPGATE:-${MCP_PROFILES_SCRIPT_DIR}/../clients/sandbox/mcpgate.py}"
# where the CA certificate is on every node (the DaemonSet puts it there)
MCP_PROFILES_NODE_CA="/var/lib/gucef-mcp/tls/ca.crt"
MCP_PROFILES_LABEL="gucef.org/mcp-profile"
MCP_PROFILES_MANAGED_LABEL="gucef.org/mcp-profile-managed"
MCP_PROFILES_SECRET_PREFIX="gucef-mcp-profile-"
MCP_PROFILES_DEFAULT_NODE_LABEL="node-role.kubernetes.io/control-plane"

# The node label of the profile nodes, checked: "key" or "key=value" as Kubernetes allows them. A value that is not
# valid falls back to the default, the narrowest choice, with a warning on stderr
mcp_profiles_node_label() {
    local label="${MCP_PROFILES_NODE_LABEL:-${MCP_PROFILES_DEFAULT_NODE_LABEL}}"
    local name='[A-Za-z0-9]([-A-Za-z0-9_.]{0,61}[A-Za-z0-9])?'
    local key="([a-z0-9]([-a-z0-9.]{0,251}[a-z0-9])?/)?${name}"
    if [[ "${label}" =~ ^${key}$ ]] || [[ "${label}" =~ ^${key}=(${name})?$ ]]; then
        echo "${label}"
    else
        echo "WARNING: MCP_PROFILE_NODE_LABEL '${label}' is no node label; the profiles go to the nodes with ${MCP_PROFILES_DEFAULT_NODE_LABEL}." >&2
        echo "${MCP_PROFILES_DEFAULT_NODE_LABEL}"
    fi
}

# The node affinity of a DaemonSet (a block of the pod spec), $1: profile (the profile nodes) or other (all other nodes)
mcp_profiles_node_affinity() {
    local label key value="" operator
    label="$(mcp_profiles_node_label)"
    key="${label%%=*}"
    if [ "${label}" = "${key}" ]; then
        if [ "$1" = "profile" ]; then operator=Exists; else operator=DoesNotExist; fi
    else
        value="${label#*=}"
        if [ "$1" = "profile" ]; then operator=In; else operator=NotIn; fi
    fi
    echo "      affinity:"
    echo "        nodeAffinity:"
    echo "          requiredDuringSchedulingIgnoredDuringExecution:"
    echo "            nodeSelectorTerms:"
    echo "              - matchExpressions:"
    echo "                  - key: ${key}"
    echo "                    operator: ${operator}"
    case "${operator}" in
        In|NotIn) echo "                    values: [\"${value}\"]" ;;
    esac
    return 0
}

# What the profiles depend on, one line per object: the ConfigMaps of profiles, the cluster IPs of all Services, the
# Secrets of the profiles (also for a Secret that was removed by hand)
mcp_profiles_fingerprint() {
    ${KUBECTL} get configmap -A -l "${MCP_PROFILES_LABEL}=true" -o jsonpath='{range .items[*]}{.metadata.namespace}/{.metadata.name} {.metadata.resourceVersion}{"\n"}{end}' 2>/dev/null
    ${KUBECTL} get svc -A -o jsonpath='{range .items[*]}{.metadata.namespace}/{.metadata.name} {.spec.clusterIP}{"\n"}{end}' 2>/dev/null
    ${KUBECTL} get secret -A -l "${MCP_PROFILES_MANAGED_LABEL}=true" -o jsonpath='{range .items[*]}{.metadata.namespace}/{.metadata.name} {.metadata.resourceVersion}{"\n"}{end}' 2>/dev/null
}

# A server certificate for a profile Service: keeps the one there is while it is good
# $1 directory of the profile in the work directory (san.want, and tls.crt, tls.key, san of the Secret when there are)
mcp_profiles_issue_certificate() {
    local dir="$1" san days="${CERT_DAYS:-730}" renew="${RENEW_SECONDS:-5184000}"
    san="$(cat "${dir}/san.want")"
    if [ -s "${dir}/tls.crt" ] && [ -s "${dir}/tls.key" ] && [ "$(cat "${dir}/san" 2>/dev/null)" = "${san}" ] &&
       openssl x509 -in "${dir}/tls.crt" -noout -checkend "${renew}" > /dev/null 2>&1 &&
       openssl verify -CAfile "${WORK_DIR}/ca.crt" "${dir}/tls.crt" > /dev/null 2>&1; then
        return 0
    fi
    printf 'basicConstraints=CA:FALSE\nkeyUsage=critical,digitalSignature\nextendedKeyUsage=serverAuth\nsubjectAltName=%s\n' \
        "${san}" > "${dir}/ext"
    openssl req -newkey ec -pkeyopt ec_paramgen_curve:prime256v1 -nodes -keyout "${dir}/new.key" -out "${dir}/new.csr" \
        -subj "/CN=$(basename "${dir}")" > /dev/null 2>&1 &&
    openssl x509 -req -in "${dir}/new.csr" -CA "${WORK_DIR}/ca.crt" -CAkey "${WORK_DIR}/ca.key" -CAcreateserial \
        -out "${dir}/new.crt" -days "${days}" -extfile "${dir}/ext" > /dev/null 2>&1 || return 1
    mv -f "${dir}/new.key" "${dir}/tls.key" && mv -f "${dir}/new.crt" "${dir}/tls.crt" || return 1
    echo "${san}" > "${dir}/san"
    echo "  certificate ${san}"
}

# Brings the Secrets of the profiles up to date. Returns 1 when something that may pass failed; a ConfigMap that is not
# valid is logged and skipped, and is no failure
mcp_profiles_provision() (
    umask 077
    local work="${WORK_DIR}/profiles" status=0 line kind first second name
    rm -rf "${work}"
    mkdir -p "${work}" || return 1
    ${KUBECTL} get configmap -A -l "${MCP_PROFILES_LABEL}=true" -o json > "${work}/configmaps.json" &&
    ${KUBECTL} get svc -A -o json > "${work}/services.json" &&
    ${KUBECTL} get secret -A -l "${MCP_PROFILES_MANAGED_LABEL}=true" -o json > "${work}/managed.json" &&
    ${KUBECTL} get secret -A -o custom-columns=NS:.metadata.namespace,NAME:.metadata.name --no-headers > "${work}/names" &&
    ${KUBECTL} get nodes -o json > "${work}/nodes.json" || {
        echo "WARNING: the profiles cannot be read from the cluster; they stay as they are."
        return 1
    }
    python3 -I "${MCP_PROFILES_SCRIPT_DIR}/profiles.py" plan --configmaps "${work}/configmaps.json" \
        --services "${work}/services.json" --managed "${work}/managed.json" --names "${work}/names" \
        --namespace "${NAMESPACE}" --out "${work}" --mcpgate "${MCP_PROFILES_MCPGATE}" --ca-file "${MCP_PROFILES_NODE_CA}" ||
        { echo "WARNING: the profiles could not be planned; they stay as they are."; return 1; }

    # what no ConfigMap asks for any more; only names made by this mechanism are in the list
    while read -r kind first second; do
        [ "${kind}" = "remove" ] || continue
        if [[ "${second}" =~ ^${MCP_PROFILES_SECRET_PREFIX}[a-z0-9-]+$ ]] && [[ "${first}" =~ ^[a-z0-9.-]+$ ]]; then
            echo "Removing Secret ${first}/${second}"
            ${KUBECTL} delete secret "${second}" -n "${first}" --ignore-not-found > /dev/null || status=1
        fi
    done < "${work}/actions"

    while read -r kind name; do
        [ "${kind}" = "provision" ] || continue
        # a files-only profile has no Service, and so no certificate
        [ -f "${work}/${name}/san.want" ] || continue
        if ! mcp_profiles_issue_certificate "${work}/${name}"; then
            echo "WARNING: cannot make the certificate of profile ${name}."
            status=1
        fi
    done < "${work}/actions"

    python3 -I "${MCP_PROFILES_SCRIPT_DIR}/profiles.py" manifests --out "${work}" --managed "${work}/managed.json" \
        --namespace "${NAMESPACE}" --ca-crt "${WORK_DIR}/ca.crt" --mcp-urls "${WORK_DIR}/mcp-nodes" \
        --nodes "${work}/nodes.json" --node-label "$(mcp_profiles_node_label)" ||
        { echo "WARNING: the Secrets of the profiles could not be made."; return 1; }
    local failed=" "
    while read -r name first second; do
        [ -n "${name}" ] || continue
        case "${failed}" in *" ${name} "*) continue ;; esac
        if ${KUBECTL} apply --server-side --force-conflicts -f - < "${second}" > /dev/null; then
            echo "Profile ${name}: Secret ${first}/${MCP_PROFILES_SECRET_PREFIX}${name} is up to date"
        else
            echo "WARNING: cannot apply Secret ${first}/${MCP_PROFILES_SECRET_PREFIX}${name}."
            failed="${failed}${name} "
            status=1
        fi
    done < "${work}/applies"
    return "${status}"
)

# The volume of the DaemonSet gucef-mcp-profiles with the profiles (a block of the list "volumes"): one entry per Secret of a profile in
# namespace gucef-mcp. Returns 1 when the Secrets cannot be listed, in which case the DaemonSet is better left as it is
mcp_profiles_daemonset_volume() {
    local names name
    names="$(${KUBECTL} get secret -n "${NAMESPACE}" -l "${MCP_PROFILES_MANAGED_LABEL}=true" -o custom-columns=NAME:.metadata.name --no-headers)" || return 1
    echo "        - name: profiles"
    local found=false
    for name in ${names}; do
        [[ "${name}" =~ ^${MCP_PROFILES_SECRET_PREFIX}([a-z0-9-]+)$ ]] || continue
        if [ "${found}" = "false" ]; then
            echo "          projected:"
            echo "            sources:"
            found=true
        fi
        name="${BASH_REMATCH[1]}"
        cat <<EOF
              - secret:
                  name: ${MCP_PROFILES_SECRET_PREFIX}${name}
                  optional: true
                  items:
                    - key: profile.json
                      path: ${name}/profile.json
                    - key: upstream-token
                      path: ${name}/upstream-token
                    - key: caller-token
                      path: ${name}/caller-token
EOF
    done
    [ "${found}" = "true" ] || echo "          emptyDir: {}"
    return 0
}

# The shell functions of the DaemonSets of the profiles: sync_profiles copies them to a profile node, purge_profiles
# removes them from any other node. They use $owner of the script. Only directories made by sync_profiles, marked by a
# file, are changed or removed; a directory of a profile placed by hand is left alone
mcp_profiles_node_sync_function() {
    cat <<'EOF'
# copies a file when it differs, through a temporary file: readers never see half of one
put() {
    src="$1"; dst="$2"; mode="$3"
    [ -s "$src" ] || return 0
    if ! cmp -s "$src" "$dst"; then
        cp "$src" "$dst.tmp" && chmod "$mode" "$dst.tmp" && chown "$owner" "$dst.tmp" && mv -f "$dst.tmp" "$dst"
    fi
}
sync_profiles() {
    psrc="${SYNC_PROFILES_SRC:-/profiles}"
    pdst="${SYNC_PROFILES_DST:-/host/profiles}"
    marker=.gucef-mcp-managed
    mkdir -p "$pdst"
    chown "$owner" "$pdst"
    chmod 700 "$pdst"
    for dir in "$psrc"/*/; do
        [ -d "$dir" ] || continue
        name="${dir%/}"
        name="${name##*/}"
        case "$name" in ""|-*|*[!a-z0-9-]*) continue ;; esac
        [ -s "$dir/profile.json" ] && [ -s "$dir/upstream-token" ] && [ -s "$dir/caller-token" ] || continue
        target="$pdst/$name"
        if [ -e "$target" ] && [ ! -e "$target/$marker" ]; then
            continue
        fi
        if [ ! -e "$target/$marker" ]; then
            mkdir -p "$target"
            chown "$owner" "$target"
            chmod 700 "$target"
            : > "$target/$marker"
            chown "$owner" "$target/$marker"
            chmod 600 "$target/$marker"
        fi
        put "$dir/upstream-token" "$target/upstream-token" 600
        put "$dir/caller-token" "$target/caller-token" 600
        put "$dir/profile.json" "$target/profile.json" 600
    done
    for dir in "$pdst"/*/; do
        [ -e "$dir/$marker" ] || continue
        name="${dir%/}"
        name="${name##*/}"
        [ -s "$psrc/$name/profile.json" ] || rm -rf "$dir"
    done
}
purge_profiles() {
    pdst="${SYNC_PROFILES_DST:-/host/profiles}"
    marker=.gucef-mcp-managed
    [ -d "$pdst" ] || return 0
    for dir in "$pdst"/*/; do
        [ -e "$dir/$marker" ] || continue
        rm -rf "$dir"
    done
}
EOF
}

# The two DaemonSets of the profiles, as one manifest: gucef-mcp-profiles on the profile nodes copies the profiles there,
# gucef-mcp-profiles-purge on every other node (ephemeral ones included) removes what an earlier delivery left. Returns
# 1 when the Secrets of the profiles cannot be listed, in which case both are better left as they are
mcp_profiles_daemonsets() {
    local volume functions name mode affinity
    volume="$(mcp_profiles_daemonset_volume)" || return 1
    functions="$(mcp_profiles_node_sync_function | sed 's/^/              /')"
    for name in gucef-mcp-profiles gucef-mcp-profiles-purge; do
        if [ "${name}" = "gucef-mcp-profiles" ]; then
            mode=sync
            affinity=profile
        else
            mode=purge
            affinity=other
        fi
        cat <<EOF
---
apiVersion: apps/v1
kind: DaemonSet
metadata:
  name: ${name}
  namespace: ${NAMESPACE}
spec:
  selector:
    matchLabels:
      app: ${name}
  template:
    metadata:
      labels:
        app: ${name}
    spec:
$(mcp_profiles_node_affinity "${affinity}")
      tolerations:
        - operator: Exists
      automountServiceAccountToken: false
      containers:
        - name: ${mode}
          image: ${SYNC_IMAGE:-busybox:1.36}
          command:
            - /bin/sh
            - -c
            - |
${functions}
              while true; do
                  owner="\$(stat -c '%u:%g' /host)"
                  ${mode}_profiles
                  sleep 30
              done
          resources:
            requests:
              cpu: 1m
              memory: 4Mi
            limits:
              memory: 16Mi
          volumeMounts:
            - name: host
              mountPath: /host
EOF
        if [ "${mode}" = "sync" ]; then
            echo "            - name: profiles"
            echo "              mountPath: /profiles"
            echo "              readOnly: true"
        fi
        echo "      volumes:"
        echo "        - name: host"
        echo "          hostPath:"
        echo "            path: /var/lib/gucef-mcp"
        echo "            type: DirectoryOrCreate"
        if [ "${mode}" = "sync" ]; then
            echo "${volume}"
        fi
    done
    return 0
}
