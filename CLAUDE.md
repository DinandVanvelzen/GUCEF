# CLAUDE.md - AI Assistant Notes for GUCEF Repository

The rules below apply to every task. The documents in the table apply to some tasks: read a document when its
condition matches the task at hand, before starting on that part, and leave it unread otherwise.

## Read when it applies

| Read | When |
|---|---|
| [docs/agentguides/project-generation.md](docs/agentguides/project-generation.md) | You add, remove or rename a source file or a module; change dependencies, defines, the C++ standard, include directories or platforms; touch `ModuleInfo.xml`, `ProjectGenInstructions.xml`, `tools/ProjectGen*` or a generated file; or need to regenerate or configure a build |
| [docs/agentguides/cpp-conventions.md](docs/agentguides/cpp-conventions.md) | You write, change or review C or C++: naming (including `m_` member prefix), include guards, namespaces, tracing, logging, memory allocation & `gucef_allocator` rules, no unattached local helper functions, pre-commit checks, compatibility macros, platform abstraction and porting, changing an interface |
| [docs/agentguides/testing.md](docs/agentguides/testing.md) | You write, change or convert test code |
| [docs/agentguides/local-llm.md](docs/agentguides/local-llm.md) | The `local-llm` MCP tools (`ask_local_llm`, `delegate_to_local_llm`, `run_and_digest`) are available in the session |
| [docs/agentguides/visual-studio.md](docs/agentguides/visual-studio.md) | The session runs inside Visual Studio, or the task involves Visual Studio, its project files (`.vcxproj`, `.sln`) or the VS MCP Server. Not for VS Code or a terminal |
| [docs/agentguides/claude-code.md](docs/agentguides/claude-code.md) | You troubleshoot Claude Code or MCP server configuration, or work through a structured task over many files |

## Always

### Generated build files

`CMakeLists.txt`, `premake4.lua`, `premake5.lua`, `Android.mk`, `projects/*` target and CI files, `.github/workflows/*`
and Visual Studio project files are generated. Do **not** edit them by hand: change the inputs and regenerate
([docs/agentguides/project-generation.md](docs/agentguides/project-generation.md)).

### Module Locations

- Platform libraries: `platform/<moduleName>/`
- Test applications: `tests/<testAppName>/`
- Plugins: `plugins/<category>/<pluginName>/`
- Tools: `tools/<toolName>/`
- Dependencies: `dependencies/<depName>/`

### Commit Messages

- Check these rules and `git log` for the style before every commit, and re-read the message against them before committing.
- Describe what the change is and why it is needed, as it stands. No prose about how things changed over time ("now", "no longer", "used to", "previously", "after this change").
- No date references (dates, "recently", "latest", "this week").
- Style of the history: one subject line (`Area: what`), then a prose body that gives the reason and the mechanism. No filler, no list of every touched file.
- Do not commit unless asked.

### When Facing Complex Changes or Multiple Errors

- **Ask for feedback/input** when changes get complex or there are multiple compile errors to fix
- Do NOT attempt to revert changes or make large-scale fixes without checking with the user first
- This avoids undoing wanted work and wasting tokens on trial-and-error approaches
- If unsure about the intended direction, stop and ask rather than guessing

### File Replacement Safety Protocol

**NEVER delete files directly when doing whole-file replacement.** Follow this protocol:
1. Write new content to a temporary file first (e.g., `filename.h.new`)
2. Check if the original file has uncommitted changes (`git status` or `git diff`)
3. If uncommitted changes exist: **ASK USER PERMISSION** before proceeding
4. Only after user approval: rename original to `.old`, rename `.new` to original
5. User can then review and delete the `.old` file

This prevents data loss from uncommitted work.

### Tests

**NEVER remove try-catch blocks from test code.** The rest is in [docs/agentguides/testing.md](docs/agentguides/testing.md).
