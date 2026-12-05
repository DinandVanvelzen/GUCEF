# The build image for C++ projects: the base of MCP_TRUEFORGE_BASE_IMAGE, so that the sandboxed coding agent of
# trueforge-agent.sh can build and test what it changes. Set that setting to this image and MCP_TRUEFORGE_ALLOW_SHELL to
# true; install.sh does not build it, see the comment at MCP_TRUEFORGE_BASE_IMAGE in mcp/config.env.example. It has no
# ENTRYPOINT and no USER: trueforge/Dockerfile supplies both, and the agent's container has no network at run time.
ARG BASE_IMAGE=debian:bookworm-slim@sha256:e67eeead736ff7bbe258ef088bff683635c561b1fcfefad0806c1df4ab49ce0e

FROM ${BASE_IMAGE}

# Compilers, make, cmake and ninja to build, ctest through cmake, git and python3 for the projects and their scripts,
# plus the shell tools the agent and the sandbox rely on, file and pkg-config to inspect and locate dependencies, and
# the X11 headers gucefCORE and the OpenSSL libraries its codec plugin are built with
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        build-essential cmake ninja-build git python3 bash grep sed findutils file pkg-config ca-certificates libx11-dev libssl-dev \
    && rm -rf /var/lib/apt/lists/*
