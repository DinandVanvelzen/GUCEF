#!/bin/bash
# ---------------------------------------------------------------------------
# The settings of the update service (GUPPatchingService) of a lab machine, made from what is installed on it. Sourced by
# install.sh (and by the rehearsal of the update path, which runs the same generator over a simulated machine); not run.
#
#   gup_generate_settings   prints the settings file (JSON) on standard output
#
# What it reads (environment; the defaults are those of a machine installed from the packages):
#   GUP_OPT_DIR         /opt                        where the installs of the products are (<name>/current)
#   GUP_CONFIG_DIR      /etc/gup-patching           the settings file and release-keys.txt (the trusted keys) are here
#   GUP_STATE_DIR       /var/lib/gup-patching       credentials (the pairing with the hub) and the log
#   GUP_CHANNEL         stable                      the channel; the architecture is added: stable-amd64, stable-arm64
#   GUP_ARCH            this machine                amd64 or arm64
#   GUP_POLICY          downloadOnly                manual: only what the hub orders; downloadOnly: new releases are staged, the
#                                                   apply is the order of the hub; automatic: also applies by itself
#   GUP_HEALTH_MODE     process                     process: the service has to run for GUP_HEALTH_SETTLE_MS without a break;
#                                                   file: the release holds run/healthy (used by the rehearsal)
#   GUP_HEALTH_SETTLE_MS 10000
#   GUP_SERVICE_CONTROL "" (systemctl)              the program that stops and starts the services
#   GUP_HEALTH_PORT     47820                       the health endpoint of the update service itself
#   GUP_REFRESH_MS      60000                       how often a repository of the hub is looked at for a newer release
#   GUP_NAME            the host name               what the node announces to the hub and pairs with
#   GUP_SKIP_PRODUCTS   "" (none)                  a space separated list of the products to leave out ("gucefMcpCi", "GUPPatchingService")
#
# The section Hub is on from the start: the service waits for the pairing (gucefLabLink pairs it, see tools/gucefLabLink) and links
# once it is there, without a restart; a hubShare repository needs it.
#
# The targets: gucef-lablink (the service gucef-lablink, after gucef-mcp), gucef-mcp (the service gucef-mcp), gucefMcpCi
# where /opt/gucef-mcp-ci is installed (no service: a swap of current), and GUPPatchingService itself (selfUpdate). A
# product that is not installed is left out. Every target accepts force push (the hub orders the update), and keeps the
# install of the package as its first rollback target (update-coexistence.sh, section 11 of the design).
# ---------------------------------------------------------------------------

gup_json_string() {
    printf '%s' "$1" | sed -e 's/\\/\\\\/g' -e 's/"/\\"/g'
}

gup_detect_arch() {
    case "$(uname -m)" in
        x86_64) echo amd64 ;;
        aarch64|arm64) echo arm64 ;;
        *) uname -m ;;
    esac
}

# gup_health_json SETTLE_MS: the health check of a service target
gup_health_json() {
    case "${GUP_HEALTH_MODE:-process}" in
        file) printf '"healthType": "file", "healthParams": { "relativePath": "run/healthy" }, "healthSettleMs": 0, "healthTimeoutMs": %s' "${GUP_HEALTH_TIMEOUT_MS:-4000}" ;;
        *) printf '"healthType": "process", "healthParams": { "minimumRunningMs": "%s" }, "healthSettleMs": %s, "healthTimeoutMs": 120000' "$1" "$1" ;;
    esac
}

gup_generate_settings() {
    local opt="${GUP_OPT_DIR:-/opt}" config_dir="${GUP_CONFIG_DIR:-/etc/gup-patching}" state_dir="${GUP_STATE_DIR:-/var/lib/gup-patching}"
    local channel="${GUP_CHANNEL:-stable}" arch="${GUP_ARCH:-$(gup_detect_arch)}" policy="${GUP_POLICY:-downloadOnly}"
    local settle="${GUP_HEALTH_SETTLE_MS:-10000}" port="${GUP_HEALTH_PORT:-47820}" skip=" ${GUP_SKIP_PRODUCTS:-} "
    local name="${GUP_NAME:-$(uname -n | tr '[:upper:]' '[:lower:]')}"
    local repositories="" targets="" product
    local have_mcp=false have_lablink=false have_ci=false

    [ -e "${opt}/gucef-mcp/current" ] && [[ "${skip}" != *" gucef-mcp "* ]] && have_mcp=true
    [ -e "${opt}/gucef-lablink/current" ] && [[ "${skip}" != *" gucef-lablink "* ]] && have_lablink=true
    [ -e "${opt}/gucef-mcp-ci/current" ] && [[ "${skip}" != *" gucefMcpCi "* ]] && have_ci=true

    gup_repository() {
        # id product
        repositories="${repositories}${repositories:+,
}        { \"id\": \"hub-$1\", \"source\": \"hubShare\", \"product\": \"$2\", \"channel\": \"${channel}-${arch}\", \"trustedKeysFile\": \"config/release-keys.txt\", \"refreshIntervalMs\": ${GUP_REFRESH_MS:-60000} }"
    }
    gup_target() {
        targets="${targets}${targets:+,
}$1"
    }

    if [ "${have_mcp}" = "true" ]; then
        gup_repository mcp gucef-mcp
        gup_target "        { \"id\": \"mcp\", \"product\": \"gucef-mcp\", \"installPath\": \"${opt}/gucef-mcp\", \"repositories\": [ \"hub-mcp\" ], \"kind\": \"service\", \"serviceName\": \"gucef-mcp\", \"policy\": \"${policy}\", \"forcePush\": \"accept\", $(gup_health_json "${settle}") }"
    fi
    if [ "${have_lablink}" = "true" ]; then
        gup_repository lablink gucef-lablink
        gup_target "        { \"id\": \"lablink\", \"product\": \"gucef-lablink\", \"installPath\": \"${opt}/gucef-lablink\", \"repositories\": [ \"hub-lablink\" ], \"kind\": \"service\", \"serviceName\": \"gucef-lablink\"$( [ "${have_mcp}" = "true" ] && printf ', "dependsOn": [ "mcp" ]' ), \"policy\": \"${policy}\", \"forcePush\": \"accept\", $(gup_health_json "${settle}") }"
    fi
    if [ "${have_ci}" = "true" ]; then
        gup_repository mcp-ci gucefMcpCi
        gup_target "        { \"id\": \"mcp-ci\", \"product\": \"gucefMcpCi\", \"installPath\": \"${opt}/gucef-mcp-ci\", \"repositories\": [ \"hub-mcp-ci\" ], \"kind\": \"stdioClient\", \"policy\": \"${policy}\", \"forcePush\": \"accept\", \"healthType\": \"none\" }"
    fi
    if [[ "${skip}" != *" GUPPatchingService "* ]]; then
        gup_repository self GUPPatchingService
        gup_target "        { \"id\": \"self\", \"product\": \"GUPPatchingService\", \"installPath\": \"${opt}/gup-patching\", \"repositories\": [ \"hub-self\" ], \"kind\": \"service\", \"serviceName\": \"gup-patching\", \"selfUpdate\": true, \"policy\": \"${policy}\", \"forcePush\": \"accept\", \"healthType\": \"external\", \"healthParams\": { \"url\": \"http://127.0.0.1:${port}/health/ready\", \"expectedStatus\": \"200\", \"timeout\": \"3000\" }, \"healthSettleMs\": 5000, \"healthTimeoutMs\": 120000 }"
    fi

    cat <<JSON
{
    "GUPPatchingService": {
        "pulseIntervalMs": 100,
        "shutdownApplyWaitMs": 60000,
        "Repositories": [
${repositories}
        ],
        "Targets": [
${targets}
        ],
        "ServiceControl": { "command": "$(gup_json_string "${GUP_SERVICE_CONTROL:-}")", "scope": "system" },
        "SelfUpdate": { "launchCommand": "$(gup_json_string "${GUP_SELF_UPDATE_LAUNCH:-}")", "launchOptions": [], "copyToHelperDirectory": true, "keepCopies": 1 },
        "Health": { "httpEnabled": true, "bindAddress": "127.0.0.1", "port": ${port}, "checkDetails": "automatic" },
        "Hub": {
            "enabled": true,
            "discovery": "mdns",
            "addresses": [],
            "key": "",
            "credentialDirectory": "$(gup_json_string "${state_dir}")/credentials",
            "name": "$(gup_json_string "${name}")"
        },
        "Logging": { "logFile": "$(gup_json_string "${state_dir}")/logs/GUPPatchingService.log", "minimalLogLevel": 1, "maxRolloverFiles": 10 }
    }
}
JSON
}
