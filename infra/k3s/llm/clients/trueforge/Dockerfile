# The sandbox image of trueforge-agent.sh and trueforge-ui.sh: TrueForge in /opt/trueforge on a base image that supplies
# the build and test tools of the agent. Built by trueforge-install.sh. TrueForge and every package it depends on are
# pinned with their integrity hashes in package-lock.json; none of their install scripts run.
ARG NODE_IMAGE=node:22-bookworm-slim@sha256:be979e5523c76fa4d5ca4ebd3099078f220aa47ec39c48ad5b5df9314debd6eb
# The default base is that image again: Node only. Another one (TRUEFORGE_BASE_IMAGE) needs bash, grep and a glibc at
# least as new as the one of Debian bookworm; Node comes from NODE_IMAGE
ARG BASE_IMAGE=node:22-bookworm-slim@sha256:be979e5523c76fa4d5ca4ebd3099078f220aa47ec39c48ad5b5df9314debd6eb

FROM ${NODE_IMAGE} AS packages
WORKDIR /opt/trueforge
COPY package.json package-lock.json ./
RUN npm ci --ignore-scripts --omit=dev --no-audit --no-fund --no-update-notifier

FROM ${BASE_IMAGE}
USER root
COPY --from=packages /usr/local/bin/node /opt/trueforge/node
COPY --from=packages /opt/trueforge/node_modules /opt/trueforge/node_modules
COPY harness.mjs tools.mjs runner.mjs ui.mjs /opt/trueforge/

ENTRYPOINT ["/opt/trueforge/node", "/opt/trueforge/runner.mjs"]
CMD []
