# Visual Studio

## Project files and builds

1. **Do NOT manually edit Visual Studio project files**
   - Visual Studio project files (`.vcxproj`, `.vcxproj.filters`, `.sln`) are **generated from CMake**
   - Do not manually edit these files to add/remove source files
   - Instead, change the ProjectGenerator inputs, regenerate ([project-generation.md](project-generation.md)) and run a build
   - The build process will regenerate the Visual Studio project files
   - After regeneration, Visual Studio will prompt to reload the modified project files

2. **Triggering builds from within Visual Studio**
   - Use the `build_solution` or `build_project` MCP tools to trigger a build from within Visual Studio
   - These tools are provided by the **VS MCP Server** extension (see Setup below)
   - Always trigger a build after regenerating the CMake files to ensure changes are picked up

## Visual Studio 2026 Pro Setup

**CRITICAL: Do NOT assume Visual Studio is not running.** In such a session the user works inside Visual Studio 2026 Pro and launches Claude Code from within it via the Claude Code Extension. If MCP tools are unavailable or a port check fails, this does NOT mean VS is not running — it may mean the VS MCP Server extension is not yet active. Before asking or stating that VS is not running, first verify by checking running processes (`tasklist | findstr devenv`). The solution is always open when this session is active.

**CRITICAL: VS MCP Server requires manual "Start server" click.** The VS MCP Server extension does NOT start automatically when Visual Studio opens. The user must manually click **"Start server"** in the VS MCP Server extension panel each time Visual Studio is launched. If `build_project` / `build_solution` and other VS MCP tools are unavailable, remind the user: **"Please click 'Start server' in the VS MCP Server extension panel inside Visual Studio."**

If you detect you are running inside Visual Studio 2026 (e.g., told so by the user, or the session context indicates it), check whether the following MCP tools are available: `build_solution`, `document_open`, `solution_info`, etc.

If these tools are **not available**, prompt the user to install the required extensions:

1. **Claude Code Extension** (chat UI inside VS):
   - https://marketplace.visualstudio.com/items?itemName=dliedke.ClaudeCodeExtension

2. **VS MCP Server** (exposes VS GUI control as MCP tools):
   - https://marketplace.visualstudio.com/items?itemName=CodingWithCalvin.VS-MCPServer
   - After installing, register it with Claude Code by running (from a standalone terminal, NOT inside a Claude session):
     ```
     claude mcp add vs-mcp-server --transport sse http://localhost:5050/sse --scope user
     ```
   - The `--scope user` flag is required to make it available across all projects (valid scopes: local, user, project, dynamic, enterprise, claudeai, managed)
   - Do NOT run this from inside a Claude session - it won't persist correctly
   - Then restart the Claude Code session so the new tools are loaded

**Available MCP tools once configured:**
- `solution_info` / `solution_open` / `solution_close` - Solution management
- `project_list` / `project_info` - Project metadata
- `document_list` / `document_active` / `document_open` / `document_read` / `document_write` - File/editor control
- `selection_get` / `selection_set` / `editor_insert` / `editor_replace` / `editor_goto_line` / `editor_find` - Editor operations
- `build_solution` / `build_project` / `clean_solution` / `build_cancel` / `build_status` - Build control
