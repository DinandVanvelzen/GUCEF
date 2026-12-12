# gupProjectGeneratorSvc

An always-on ProjectGen. It keeps the project information of a tree of modules in memory, follows the changes made to
the tree, reads again only the modules that changed and answers questions about the project over MCP (streamable HTTP
with a bearer token). It writes to the tree only when it is set to.

The prefix `gup` marks an opinionated service built on the generic platform modules (`gucef...`).

## What it does

- **Project information in memory.** `CIncrementalProjectInfo` (library `tools/ProjectGen`) gathers every module dir once and keeps
  the module information per module dir with a fingerprint of everything it was read from. A change to a file below a module
  dir makes only that module dir be read again, and only when its fingerprint changed; a build file written by a generator
  changes nothing. The project information of the whole project (dependencies, build order) is then derived again from the
  stored module information. A change to a `ModuleInfo.xml`, or a module dir appearing or going, makes the module dirs be
  searched for again; a change to processing instructions or exclude lists makes everything be read again. The result is
  identical to that of a full gathering of the same tree.
- **Watching.** One `CORE::CFileSystemDirectoryWatcher` per root dir follows the whole subtree (inotify on Linux, with watches
  placed per dir; dirs named by `--watch-ignore` get none; `.git` and `.svn` are ignored by default). Events are collected
  and read after the tree has been quiet for `--debounce-ms`. A periodic check (`--verify-interval`) and the tool `refresh` with
  `verify_all` compare the fingerprints of all module dirs, which catches what events missed (overflow of the kernel queue,
  changes made while the service was down). With `--no-watch` only that check and the `refresh` tool find changes.
- **Regenerating without touching the tree.** Generators write directly to disk. `CScratchGeneration` makes a scratch copy of
  the layout (the files generators read, the other files are made by them), points the output params of the generators at it and
  compares what they wrote with the tree. `generated_files_stale` reports the differences; `regenerate` reports them as well
  and, only when the server runs with `--allow-tree-writes`, copies the files that differ to the tree (as whole files; nothing
  is deleted). The generator `arduinocli` makes links and is not run.

## MCP tools

| Tool | Effect | What it gives |
| --- | --- | --- |
| `project_status` | read | readiness, revision, counters, pending changes |
| `refresh` | read | reads the changes now; `verify_all` also checks all module dirs |
| `list_modules` | read | modules with type and dir, filter on `text`, `tag`, `type`, `platform` |
| `module_info` | read | type and tags per platform, build order, direct dependencies (build, linker, runtime), direct dependents |
| `dependency_closure` | read | everything a module needs, in build order |
| `dependents_of` | read | the modules that depend on a module, directly or transitively |
| `which_module_has_file` | read | the module whose dir holds a path |
| `generated_files_stale` | read | generated files that are missing or differ from what regeneration makes, with the first differing line |
| `diff_since_commit` | read | changed and untracked files since a commit, per module, optionally with the dependents |
| `regenerate` | read; destructive with `--allow-tree-writes` | what regeneration would change for the given modules; writes it when the server allows |

Names, paths and file lines in answers come from the project: a client treats them as data.

## Running it

```
gupProjectGeneratorSvc --root-dir /path/to/repo --config /path/to/repo/projects/ProjectGenerator.ini \
    --scratch-dir ~/.cache/gupProjectGeneratorSvc/scratch --token-file ~/.config/gupProjectGeneratorSvc/token
```

- `--config` loads the platform definitions and the params (`[Bootstrap\Main\AppArgs]`) of a ProjectGenerator ini; the ini
  variables such as `$ENVVAR:GUCEF_HOME$` need `GUCEF_HOME` set. `--param KEY=VALUE` overrides a param.
- The scratch dir must be outside every root dir; it is emptied by each generation.
- The token file is made when missing (`--token-file-mode owner-only`, the default) or read as a mounted secret.
- It listens on `127.0.0.1:38797` by default. Anything else than loopback needs `--allow-non-loopback` and `--allowed-host`,
  or `--tls-cert` and `--tls-key`.
- The plugins `dstorepluginPARSIFALXML`, `dstorepluginJSONPARSER` and `codecspluginSTBRUMMEHASH` are loaded from the dir of the program.

### systemd user unit

`systemd/gupProjectGeneratorSvc.service` is a user unit with the paths of a checkout in `~/CODE/GUCEF`: copy it to
`~/.config/systemd/user/`, adjust the paths, `systemctl --user daemon-reload`, `systemctl --user enable --now gupProjectGeneratorSvc`
and `loginctl enable-linger $USER` to keep it running without a login. The unit lets the service write to its scratch dir and its
token dir only.

### Client

Any MCP client with the URL `http://127.0.0.1:38797/mcp` and `Authorization: Bearer <token>`. For Claude Code:

```
claude mcp add --transport http projectgen http://127.0.0.1:38797/mcp --header "Authorization: Bearer $(cat ~/.config/gupProjectGeneratorSvc/token)"
```

## Build and test

```
cmake -G Ninja -S projects/CMake/targets/GUCEF_exe_gupProjectGeneratorSvc -B common/bin/CBNINJA_gupProjectGeneratorSvc \
      -DCMAKE_BUILD_TYPE=debug -DBUILD_SHARED_LIBS=ON -DCMAKE_POLICY_VERSION_MINIMUM=3.5
ninja -C common/bin/CBNINJA_gupProjectGeneratorSvc
```

The tests (`tests/gupProjectGeneratorSvc_TestApp`) build a fixture tree on the fly, edit it, assert the incremental update (which
module dirs were read again), and assert the results of the MCP tools through an MCP client. They also run the tests of the
incremental project information and scratch generation from `tests/ProjectGen_TestApp`.
