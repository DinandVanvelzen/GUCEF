# AssetToolsMcp

The asset tools of `gucefASSETSTORE` (`CAssetToolSet`) as an MCP server, for a client that starts it as a child process
(stdio) or connects to it (`--mcp-transport`). The program hosts the tools and has no logic of its own. It needs no
operating system packages of its own.

## Modes

* **Local** (default): the asset store service runs in the process, with the converter pipeline as its converter hook
  (`AssetStoreConverterHook`). It needs a settings file.
* **Remote** (`--remote HOST:PORT|lan`): the tools work on the asset store service of a server (`AssetStoreService`). The
  program is a paired device of that service and keeps its credentials in `--data-dir`.

## Command line

| Option | Meaning |
|---|---|
| `--config FILE` | the settings, or the environment variable `GUCEF_ASSETTOOLS_CONFIG`; optional in the remote mode |
| `--mcp-profile find\|rig\|anim\|publish\|workflow\|full` | the tool profile; default that of the exposure file |
| `--mcp-config FILE`, `--mcp-transport TYPE[,key=value]` | transports besides stdio |
| `--bootstrap FILE` | local mode: the plugins to load, default `AssetToolsMcp_bootstrap.ini` next to the program |
| `--log-file FILE` | logging to a file besides standard error |
| `--remote HOST:PORT\|lan`, `--data-dir DIR` | remote mode: the session listener of the service (or found on the local network) and the folder of this device |
| `--pair-code CODE`, `--pairing-endpoint HOST:PORT`, `--device-name NAME`, `--pair-only` | pairing with the code of a pairing window of the server (`AssetStoreService --admin pair-open --kind relay --roles owner,mcp`) |

Exit codes: 0 after the input ended, 2 bad options, 3 no JSON codec, a plugin of the bootstrap file or settings refused,
4 the service or the transport did not start, 8 `--pair-only` did not pair.

## Settings

One JSON object; an unknown section refuses the file.

| Section | Mode | Content |
|---|---|---|
| `Plugins` | both | names of further plugins next to the program |
| `AssetToolSet` | both | the tool set: `roots`, `exposureFile` (which groups of tools are open), `profile`, `auditFile`, limits |
| `McpServer` | both | the settings of the MCP server |
| `RenderHook` | both | contact sheets of `render_sheet`: the `AssetWorkbench` executable (default the one next to this program), the capture folder, limits |
| `AssetStoreService`, `ConverterHook`, `PipelineOperations` | local | the service and its conversion |
| `RemoteAssetStore` | remote | endpoint, credentials, reconnection, LAN discovery |

## Plugins

Local mode loads the plugins of `AssetToolsMcp_bootstrap.ini` (`_d` in a debug build) next to the program: the codecs,
the table database, the archive file systems, the image codecs and texture compressors, the importers and the cookers. A
required plugin that does not load ends the program with code 3. The list is the `RuntimeDependencies` of
`ModuleInfo.xml`.

Remote mode reads no bootstrap file. It loads `dstorepluginJSONPARSER`, `codecspluginMONOCYPHER` (required) and
`imgpluginFreeImage` (scaling of large contact sheets), and the plugins the settings name.

`infra/k3s/assettools` runs the remote mode in a container.
