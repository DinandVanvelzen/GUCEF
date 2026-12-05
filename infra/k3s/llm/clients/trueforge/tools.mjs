/*
 * The file and shell tools of the agent: an MCP server (streamable HTTP, JSON responses) on the loopback interface of
 * the container, which TrueForge connects to as a remote MCP server. TrueForge itself gets no sandbox provider, so
 * these are the only tools that touch files. They act below the workspace directory only; the shell tool, offered when
 * it is enabled, runs in the container with everything the container allows.
 */
import { spawn } from 'node:child_process';
import fs from 'node:fs';
import http from 'node:http';
import path from 'node:path';

const OUTPUT_CHARS = 30000;
const READ_LINES = 1000;
const LINE_CHARS = 2000;
const FILE_BYTES = 10 * 1024 * 1024;
const WALK_ENTRIES = 200000;
const GLOB_RESULTS = 1000;
const SHELL_SECONDS = 600;
const REQUEST_BYTES = 16 * 1024 * 1024;

class ToolError extends Error {}

function isInside(file, root) {
    return file === root || file.startsWith(root.endsWith('/') ? root : root + '/');
}

/** The absolute path of 'name', which has to stay below 'root' after every symbolic link on the way is followed */
function resolveInside(root, name) {
    if (typeof name !== 'string' || name === '' || name.includes('\0'))
        throw new ToolError('a path is needed');
    const file = path.resolve(root, name);
    let existing = file;
    const missing = [];
    for (;;) {
        try {
            fs.lstatSync(existing);
            break;
        } catch (error) {
            if (error.code !== 'ENOENT')
                throw new ToolError(`${name}: ${error.code}`);
            missing.unshift(path.basename(existing));
            existing = path.dirname(existing);
        }
    }
    let real;
    try {
        real = fs.realpathSync(existing);
    } catch {
        throw new ToolError(`${name}: a symbolic link that leads nowhere`);
    }
    const result = path.join(real, ...missing);
    if (!isInside(result, root))
        throw new ToolError(`${name} is outside of the repository`);
    return result;
}

function readText(file, name) {
    const info = fs.statSync(file);
    if (!info.isFile())
        throw new ToolError(`${name} is not a file`);
    if (info.size > FILE_BYTES)
        throw new ToolError(`${name} is larger than ${FILE_BYTES} bytes`);
    return fs.readFileSync(file, 'utf8');
}

function capped(text, limit = OUTPUT_CHARS) {
    if (text.length <= limit)
        return text;
    const head = Math.floor(limit / 3);
    return `${text.slice(0, head)}\n[... ${text.length - limit} characters left out ...]\n${text.slice(head - limit)}`;
}

function globExpression(pattern) {
    let expression = '';
    for (let i = 0; i < pattern.length; ++i) {
        const c = pattern[i];
        if (c === '*' && pattern[i + 1] === '*') {
            ++i;
            if (pattern[i + 1] === '/') {
                ++i;
                expression += '(?:.*/)?';
            } else
                expression += '.*';
        } else if (c === '*')
            expression += '[^/]*';
        else if (c === '?')
            expression += '[^/]';
        else
            expression += c.replace(/[.+^${}()|[\]\\]/g, '\\$&');
    }
    return new RegExp(`^${expression}$`);
}

/** The files below 'root', symbolic links not followed */
function* walk(root) {
    const pending = [''];
    let count = 0;
    while (pending.length > 0) {
        const directory = pending.pop();
        let entries;
        try {
            entries = fs.readdirSync(path.join(root, directory), { withFileTypes: true });
        } catch {
            continue;
        }
        for (const entry of entries) {
            if (++count > WALK_ENTRIES)
                return;
            const relative = directory ? `${directory}/${entry.name}` : entry.name;
            if (entry.isDirectory()) {
                if (entry.name !== '.git')
                    pending.push(relative);
            } else
                yield relative;
        }
    }
}

/** Runs a program in the directory 'cwd'. Its process group ends with it. @return { code, output, timedOut } */
function execute(program, args, cwd, seconds) {
    return new Promise((resolve) => {
        let output = '';
        let timedOut = false;
        let done = false;
        const environment = { ...process.env };
        for (const key of Object.keys(environment)) {
            if (key.startsWith('TF_'))
                delete environment[key];
        }
        const child = spawn(program, args, { cwd, env: environment, detached: true, stdio: ['ignore', 'pipe', 'pipe'] });
        const add = (data) => {
            output += data;
            if (output.length > 4 * OUTPUT_CHARS)
                output = capped(output, 2 * OUTPUT_CHARS);
        };
        child.stdout.setEncoding('utf8').on('data', add);
        child.stderr.setEncoding('utf8').on('data', add);
        const kill = () => {
            try {
                process.kill(-child.pid, 'SIGKILL');
            } catch {
                // gone already
            }
        };
        const timer = setTimeout(() => {
            timedOut = true;
            kill();
        }, seconds * 1000);
        const finish = (code) => {
            if (done)
                return;
            done = true;
            clearTimeout(timer);
            kill();                                     // what the command left running
            child.stdout.destroy();
            child.stderr.destroy();
            resolve({ code, output, timedOut });
        };
        child.on('error', (error) => {
            output += error.message;
            finish(127);
        });
        child.on('close', (code) => finish(code ?? 137));
        // a process in the background may hold the pipes open after the command ended
        child.on('exit', (code) => setTimeout(() => finish(code ?? 137), 500));
    });
}

const text = (description) => ({ type: 'string', description });
const integer = (description) => ({ type: 'integer', description });

function tool(name, description, properties, required, readOnly, run) {
    return {
        descriptor: {
            name,
            description,
            inputSchema: { type: 'object', properties, required, additionalProperties: false },
            annotations: { readOnlyHint: readOnly, destructiveHint: !readOnly, openWorldHint: false },
        },
        run,
    };
}

function makeTools(root, shell, readOnly = false) {
    const tools = [
        tool('read_file', 'Reads a text file of the repository. Lines are numbered.',
            { path: text('path of the file'), offset: integer('first line, from 1'), limit: integer('number of lines') },
            ['path'], true, (a) => {
                const lines = readText(resolveInside(root, a.path), a.path).split('\n');
                if (lines[lines.length - 1] === '')
                    lines.pop();
                const first = Math.max(1, Number(a.offset) || 1);
                const count = Math.max(1, Number(a.limit) || READ_LINES);
                const part = lines.slice(first - 1, first - 1 + count).map((line, i) =>
                    `${first + i}\t${line.length > LINE_CHARS ? line.slice(0, LINE_CHARS) + '[...]' : line}`);
                const rest = lines.length - (first - 1 + part.length);
                return capped(part.join('\n') + (rest > 0 ? `\n[${rest} more lines: use offset]` : '')) || '(empty)';
            }),
        ...(readOnly ? [] : [
            tool('write_file', 'Writes a file of the repository, replacing it. Directories are made as needed.',
                { path: text('path of the file'), content: text('the whole content') }, ['path', 'content'], false, (a) => {
                    if (typeof a.content !== 'string')
                        throw new ToolError('content is needed');
                    const file = resolveInside(root, a.path);
                    fs.mkdirSync(path.dirname(file), { recursive: true });
                    fs.writeFileSync(file, a.content);
                    return `wrote ${a.path}`;
                }),
            tool('edit_file', 'Replaces text in a file of the repository. old_string must occur exactly once unless replace_all.',
                { path: text('path of the file'), old_string: text('the exact text to replace'), new_string: text('the replacement'),
                  replace_all: { type: 'boolean', description: 'replace every occurrence' } },
                ['path', 'old_string', 'new_string'], false, (a) => {
                    const file = resolveInside(root, a.path);
                    const content = readText(file, a.path);
                    if (typeof a.old_string !== 'string' || a.old_string === '' || typeof a.new_string !== 'string')
                        throw new ToolError('old_string and new_string are needed');
                    const parts = content.split(a.old_string);
                    if (parts.length === 1)
                        throw new ToolError(`old_string does not occur in ${a.path}`);
                    if (parts.length > 2 && a.replace_all !== true)
                        throw new ToolError(`old_string occurs ${parts.length - 1} times in ${a.path}: add context, or set replace_all`);
                    fs.writeFileSync(file, parts.join(a.new_string));
                    return `edited ${a.path}: ${parts.length - 1} replacement(s)`;
                }),
        ]),
        tool('glob', 'Lists files of the repository whose path matches a pattern: * within a directory, ** across directories.',
            { pattern: text('for example src/**/*.cpp') }, ['pattern'], true, (a) => {
                if (typeof a.pattern !== 'string' || a.pattern === '')
                    throw new ToolError('pattern is needed');
                const expression = globExpression(a.pattern.replace(/^\.\//, ''));
                const found = [];
                for (const file of walk(root)) {
                    if (expression.test(file) && found.push(file) > GLOB_RESULTS)
                        break;
                }
                found.sort();
                if (found.length === 0)
                    return 'no file matches';
                return capped(found.slice(0, GLOB_RESULTS).join('\n') + (found.length > GLOB_RESULTS ? '\n[more files]' : ''));
            }),
        tool('grep', 'Searches the files of the repository for an extended regular expression; reports file:line:text.',
            { pattern: text('the regular expression'), path: text('file or directory to search, default: everything') },
            ['pattern'], true, async (a) => {
                if (typeof a.pattern !== 'string' || a.pattern === '')
                    throw new ToolError('pattern is needed');
                const where = path.relative(root, resolveInside(root, a.path || '.')) || '.';
                const result = await execute('grep', ['-rnIE', '--exclude-dir=.git', '-e', a.pattern, '--', where], root, 60);
                if (result.code === 1 && !result.output)
                    return 'no match';
                if (result.code !== 0 && result.code !== 1)
                    throw new ToolError(capped(result.output || `grep ended with ${result.code}`, 2000));
                return capped(result.output);
            }),
    ];
    if (shell && !readOnly) {
        tools.push(tool('bash', 'Runs a shell command in the repository, inside the sandbox: no network.',
            { command: text('the command'), timeout_seconds: integer(`default ${SHELL_SECONDS}`) }, ['command'], false, async (a) => {
                if (typeof a.command !== 'string' || a.command.trim() === '')
                    throw new ToolError('command is needed');
                const seconds = Math.min(Math.max(1, Number(a.timeout_seconds) || SHELL_SECONDS), 3600);
                const result = await execute('bash', ['-c', a.command], root, seconds);
                const outcome = result.timedOut ? `stopped after ${seconds} s` : `exit code ${result.code}`;
                const report = `${capped(result.output)}\n[${outcome}]`;
                if (result.timedOut || result.code !== 0)
                    throw new ToolError(report);
                return report;
            }));
    }
    return tools;
}

/**
 * @return an HTTP server for the MCP endpoint /mcp with the tools for 'root' (a real path).
 * 'called(name, args, error)' is told every tool call; error is null when it succeeded
 */
export function createToolServer({ root, shell, readOnly = false, called = () => {} }) {
    const tools = makeTools(root, shell, readOnly);

    async function handle(message) {
        const { method, params = {} } = message;
        if (method === 'initialize')
            return { protocolVersion: params.protocolVersion, capabilities: { tools: {} }, serverInfo: { name: 'workspace', version: '1' } };
        if (method === 'ping')
            return {};
        if (method === 'tools/list')
            return { tools: tools.map((t) => t.descriptor) };
        if (method === 'tools/call') {
            const found = tools.find((t) => t.descriptor.name === params.name);
            const args = params.arguments || {};
            let output;
            let failure = null;
            try {
                if (!found)
                    throw new ToolError(`there is no tool ${params.name}`);
                output = await found.run(args);
            } catch (error) {
                output = error instanceof ToolError ? error.message : `${error.code || error.name}: ${error.message}`;
                failure = output;
            }
            called(params.name, args, failure);
            return { content: [{ type: 'text', text: output }], isError: failure !== null };
        }
        return undefined;
    }

    return http.createServer((request, response) => {
        const reply = (status, body) => {
            response.writeHead(status, body ? { 'content-type': 'application/json' } : {});
            response.end(body ? JSON.stringify(body) : undefined);
        };
        if (request.url !== '/mcp' || request.method !== 'POST') {
            request.resume();
            reply(request.url !== '/mcp' ? 404 : 405);
            return;
        }
        const chunks = [];
        let size = 0;
        request.on('data', (chunk) => {
            size += chunk.length;
            if (size > REQUEST_BYTES)
                request.destroy();
            else
                chunks.push(chunk);
        });
        request.on('end', async () => {
            let message;
            try {
                message = JSON.parse(Buffer.concat(chunks).toString('utf8'));
            } catch {
                reply(400, { jsonrpc: '2.0', id: null, error: { code: -32700, message: 'not JSON' } });
                return;
            }
            if (message.id === undefined || message.method === undefined) {
                reply(202);                             // a notification, or an answer to nothing
                return;
            }
            const result = await handle(message);
            reply(200, result === undefined
                ? { jsonrpc: '2.0', id: message.id, error: { code: -32601, message: `unknown method ${message.method}` } }
                : { jsonrpc: '2.0', id: message.id, result });
        });
    });
}
