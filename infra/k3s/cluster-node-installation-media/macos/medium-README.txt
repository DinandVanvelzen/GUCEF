GUCEF lab, installation medium for a Mac
========================================

This medium installs, natively on macOS and without Docker or Kubernetes, for the user that runs the installer:

  * the lab link (gucefLabLink): this Mac joins the lab as a machine, announces itself, and keeps the MCP services of the
    lab registered with Claude Code
  * the CI MCP server (gucefMcpCi): registered with Claude Code as "ci"; it builds and tests through the CI of the lab
  * the local LLM MCP server (gucefMcpLocalLlm): registered with Claude Code as "local-llm"
  * on request, a Forgejo build runner (labels gucef-macos and gucef-macos-<arch>) that takes the macOS builds of the lab
  * on request, a k3s node of the cluster in a Linux virtual machine of this Mac

Install (as the user the work is done as, in a Terminal of the logged in session; not as root, not with sudo):

    bash install.sh

Options:
    --secret S              the lab secret (else lab-secret on this medium, else the machine waits for approval on the cluster)
    --approval              do not use a secret: the cluster approves the machine (gucefLabLink --list, --approve)
    --machine-name NAME     the name the machine announces (default the local host name)
    --claude-command PATH   the claude program (default: found on the PATH and the usual places)
    --llm-endpoint URL      an OpenAI compatible server for the local LLM MCP server, for example http://host:8080
                            (without it the server chains to the LLM servers of the lab, see below)
    --with-runner           also set up the Forgejo build runner (forgejo-runner/setup.sh) from what the lab gives this Mac;
                            overrides: --forgejo-url URL, --runner-token-file FILE, --runner-labels LABELS
    --with-linux-node       also run a k3s node of the cluster in a Linux virtual machine of this Mac (Lima, Apple's
                            Virtualization framework; DRAFT, see linux-node/README.md); the lab link joins it to the cluster.
                            Sizes: --linux-node-cpus N, --linux-node-memory SIZE, --linux-node-disk SIZE
    --allow-downgrade       install an older version than the installed one
    --no-start              install, do not load the launchd agents

What the lab gives this Mac once it is approved (the lab link asks for it over its authenticated link, every few minutes):
    * the LLM servers of the lab (and their key): the local LLM MCP server uses them, so it chains to the node that has an LLM
    * with --with-runner, for every CI solution the lab allows this Mac a runner of (0 to N, by name: forgejo, jenkins, ...):
      its address, the registration token and the labels. The agent org.gucef.lablink-runner-sync (every ten minutes) calls
      the handler of that name (runner-handlers/<name>.sh; forgejo is on this medium) which registers and starts the runner by
      itself; nothing has to be copied by hand. A handler for another CI system is a script of the same kind, in
      runner-handlers/ of this medium or in ~/Library/Application Support/gucef-lab/runner-handlers/.

Running install.sh again is safe: it installs only what changed, restarts only what changed, and keeps the settings.
Needs the Xcode command line tools for the runner only; the programs on this medium are built for one architecture
(see payload/).

Where things go (all under the home of the user):
    ~/Library/Application Support/gucef-lab/         the programs (versions, "current" points at the active one)
    ~/Library/Application Support/gucef-lablink/     state of the lab link: secret, settings.env (edit to change)
    ~/Library/Application Support/gucef-mcp/         what the MCP servers keep
    ~/Library/LaunchAgents/org.gucef.lablink.plist   the lab link, started at login
    ~/Library/Logs/gucef-lab/                        logs

Remove: bash uninstall.sh [--purge]   (--purge also deletes the secret and the state; it removes the Linux machine too)

SHA256SUMS holds the checksums of every file on the medium; install.sh verifies them first.
