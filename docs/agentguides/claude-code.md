# Claude Code

## Investigating Claude Code / MCP Issues

- When troubleshooting Claude Code configuration or MCP server issues, check `~/.claude.json` (home directory) — this file contains the actual runtime state including registered MCP servers, per-project settings, and tool allowlists
- Do NOT assume the configuration is missing just because it's not in `~/.claude/settings.json` — they serve different purposes
- Read the file contents before drawing conclusions; do not guess at what might be configured

## Progress Tracking for Multi-File Tasks

- **When doing structured tasks across multiple files (like converting all tests), use the planning tools**
- Call `plan` at the start to create a tracked plan with steps for each file
- Use `update_plan_progress` to mark files as completed
- This prevents re-reading already-processed files and wasting tokens
- Keep mental notes of what's already been accomplished in the current session
- If interrupted, check the plan state before resuming work
