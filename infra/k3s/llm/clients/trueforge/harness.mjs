/*
 * What runner.mjs and ui.mjs share: the way to the LLM server and to the MCP servers of the host, the TrueForge server
 * in the container and its API.
 *
 * The container reaches the LLM server through the unix socket TF_SOCKET, which the script outside serves; here it
 * appears as a port on the loopback interface. TrueForge runs in its local (standalone) mode, listens on the loopback
 * interface only, and gets no sandbox provider: files and commands are the business of the tools of tools.mjs.
 */
import { spawn } from 'node:child_process';
import fs from 'node:fs';
import http from 'node:http';
import net from 'node:net';

const SERVER = '/opt/trueforge/node_modules/@truefoundry/trueforge/dist/cli.js';
const START_SECONDS = 120;

export const PROVIDER = 'local-llm';
export const MODEL = `${PROVIDER}/local`;
export const TOOLS = 'workspace';

export function listen(server, ...where) {
    return new Promise((resolve, reject) => {
        server.once('error', reject);
        server.listen(...where, () => {
            server.off('error', reject);
            resolve(server.address());
        });
    });
}

/** @return a server that passes each connection to what 'target' connects to */
export function forwarder(target) {
    return net.createServer({ allowHalfOpen: true }, (client) => {
        const upstream = net.connect({ ...target, allowHalfOpen: true });
        client.on('error', () => upstream.destroy());
        upstream.on('error', () => client.destroy());
        client.pipe(upstream);
        upstream.pipe(client);
    });
}

/** The loopback port that leads to the LLM socket */
export async function forwardLlm(socketPath) {
    const server = forwarder({ path: socketPath });
    return (await listen(server, 0, '127.0.0.1')).port;
}

function freePort() {
    const server = net.createServer();
    return listen(server, 0, '127.0.0.1').then(({ port }) => new Promise((resolve) => server.close(() => resolve(port))));
}

/** The environment of the TrueForge server: nothing of the container's own, nothing that reports anywhere */
function serverEnvironment({ home, database, port, seconds }) {
    const ms = String(seconds * 1000);
    return {
        PATH: process.env.PATH || '/usr/local/bin:/usr/bin:/bin',
        HOME: home, TMPDIR: '/tmp',
        NODE_ENV: 'production', STANDALONE: 'true', HOST: '127.0.0.1', PORT: String(port), SQLITE_PATH: database,
        SENTRY_ENABLED: 'false', DO_NOT_TRACK: '1',
        // its guard against requests into private networks has to let the tools and the LLM of this container through
        OUTBOUND_URL_ALLOWED_HOSTS: '["127.0.0.1"]',
        // a local model may process a long prompt for minutes before the first byte of its answer
        MODEL_HTTP_HEADERS_TIMEOUT_MS: ms, MODEL_HTTP_BODY_TIMEOUT_MS: ms,
        MCP_REQUEST_TIMEOUT_MS: ms, MCP_HTTP_HEADERS_TIMEOUT_MS: ms, MCP_HTTP_BODY_TIMEOUT_MS: ms,
        SERVER_EXECUTION_TIMEOUT_SECONDS: String(seconds + 60),
    };
}

/** What the script outside answers to a GET on one of its sockets; null when it does not */
export function ask(socketPath, path) {
    return new Promise((resolve) => {
        const request = http.get({ socketPath, path, timeout: 60000 }, (response) => {
            let data = '';
            response.setEncoding('utf8');
            response.on('data', (chunk) => { data += chunk; });
            response.on('end', () => {
                try {
                    resolve(response.statusCode === 200 ? JSON.parse(data) : null);
                } catch {
                    resolve(null);
                }
            });
        });
        request.on('timeout', () => request.destroy());
        request.on('error', () => resolve(null));
    });
}

/** The name TrueForge knows an MCP server of this machine by */
export const hostServer = (name) => `gucef-${name}`;

const HOST_SERVERS = {
    llm: 'Local LLMs of the host machine: status, models, questions about files, delegated tasks',
    ci: 'Lab CI of the host machine: build runs, reports, images and releases',
    profile: 'The tools of the application this task is for',
};

/**
 * Registers a server of the MCP gate outside (sandbox/mcpgate.py), which 'port' leads to. The gate adds the token and
 * decides which tools there are
 */
export function configureHostServer(server, port, name) {
    return server.api('PUT', '/api/v1/settings/mcp-servers', {
        manifest: { type: 'remote', name: hostServer(name), url: `http://127.0.0.1:${port}/${name}/mcp`,
                    description: HOST_SERVERS[name] || name },
    });
}

/**
 * The entry of an agent for such a server: the tools 'approval' names, and any marked as writing, need approval; none of
 * them when the gate says the operator approved them all ('preapproved': the server of a profile)
 */
export function hostServerSpec(name, approval, preapproved = false) {
    return { name: hostServer(name), enable_tools: ['@all'],
             require_approval_for_tools: preapproved ? [] : ['@write', '@destructive', ...approval], preload: true };
}

/** Starts TrueForge. @return { child, port, api, tail() } once its API answers */
export async function startTrueForge({ home, database, port = 0, seconds, extra = {}, echo = false }) {
    port = port || await freePort();
    fs.mkdirSync(home, { recursive: true });
    const environment = { ...serverEnvironment({ home, database, port, seconds }), ...extra };
    const child = spawn(process.execPath, [SERVER], { env: environment, cwd: home, detached: true, stdio: ['ignore', 'pipe', 'pipe'] });
    const lines = [];
    const keep = (data) => {
        if (echo)
            process.stdout.write(data);
        lines.push(...String(data).split('\n').filter((line) => line.trim()));
        lines.splice(0, lines.length - 30);
    };
    child.stdout.on('data', keep);
    child.stderr.on('data', keep);
    let ended = null;
    const exited = new Promise((resolve) => child.on('exit', (code, signal) => {
        ended = code ?? signal;
        resolve(ended);
    }));
    const server = {
        child, port, exited,
        api: (method, path, body) => api(port, method, path, body),
        tail: () => lines.join('\n'),
        kill: (signal = 'SIGKILL') => {
            try {
                process.kill(-child.pid, signal);
            } catch {
                // gone already
            }
        },
    };
    const deadline = Date.now() + START_SECONDS * 1000;
    for (;;) {
        if (ended !== null)
            throw new Error(`TrueForge ended while starting (${ended}):\n${server.tail()}`);
        try {
            await server.api('GET', '/api/v1/capabilities');
            return server;
        } catch (error) {
            if (Date.now() > deadline) {
                server.kill();
                throw new Error(`TrueForge did not start within ${START_SECONDS} s: ${error.message}\n${server.tail()}`);
            }
        }
        await new Promise((resolve) => setTimeout(resolve, 200));
    }
}

/** One request to the API of TrueForge; no timeouts of its own. @return the parsed body. Throws for a status >= 300 */
export function api(port, method, path, body) {
    return new Promise((resolve, reject) => {
        const content = body === undefined ? null : Buffer.from(JSON.stringify(body));
        const headers = content ? { 'content-type': 'application/json', 'content-length': content.length } : {};
        const request = http.request({ host: '127.0.0.1', port, method, path, headers }, (response) => {
            let data = '';
            response.setEncoding('utf8');
            response.on('data', (chunk) => { data += chunk; });
            response.on('error', reject);
            response.on('end', () => {
                if (response.statusCode >= 300) {
                    reject(new Error(`${method} ${path}: ${response.statusCode} ${data.slice(0, 500)}`));
                    return;
                }
                try {
                    resolve(JSON.parse(data));
                } catch {
                    reject(new Error(`${method} ${path}: the answer is not JSON`));
                }
            });
        });
        request.on('error', reject);
        request.end(content ?? undefined);
    });
}

/** Posts a turn and calls 'event' for each event of its stream. Resolves when the stream ends */
export function streamTurn(port, sessionId, task, event) {
    return new Promise((resolve, reject) => {
        const content = Buffer.from(JSON.stringify({ input: [{ type: 'user.message', content: task }], stream: true }));
        const path = `/api/v1/sessions/${encodeURIComponent(sessionId)}/turns`;
        const headers = { 'content-type': 'application/json', 'content-length': content.length, accept: 'text/event-stream' };
        const request = http.request({ host: '127.0.0.1', port, method: 'POST', path, headers }, (response) => {
            let buffer = '';
            response.setEncoding('utf8');
            if (response.statusCode >= 300) {
                response.on('data', (chunk) => { buffer += chunk; });
                response.on('end', () => reject(new Error(`the turn was refused: ${response.statusCode} ${buffer.slice(0, 500)}`)));
                return;
            }
            response.on('data', (chunk) => {
                buffer += chunk;
                const lines = buffer.split('\n');
                buffer = lines.pop();
                for (const line of lines) {
                    if (!line.startsWith('data:'))
                        continue;
                    let parsed;
                    try {
                        parsed = JSON.parse(line.slice(5));
                    } catch {
                        continue;
                    }
                    event(parsed);
                }
            });
            response.on('error', reject);
            response.on('end', resolve);
        });
        request.on('error', reject);
        request.end(content);
    });
}

/** The answer tokens a request may take: as configured, else a quarter of the context, at most 16384 */
export function outputTokens(context, configured) {
    if (configured > 0)
        return configured;
    return context > 0 ? Math.min(16384, Math.max(256, Math.floor(context / 4))) : 8192;
}

/** Makes the LLM server the model provider MODEL */
export function configureModel(server, { llmPort, model, context, maxTokens }) {
    const properties = { max_output_tokens: outputTokens(context, maxTokens) };
    if (context > 0)
        properties.context_length = context;
    return server.api('PUT', '/api/v1/settings/model-providers', {
        manifest: {
            type: 'custom', name: PROVIDER, base_url: `http://127.0.0.1:${llmPort}/v1`,
            auth: { api_key: 'local' },         // the real key stays outside, the script there adds it
            models: [{ name: 'local', model_id: model, properties }],
        },
    });
}

/** Registers the tool server of tools.mjs */
export function configureTools(server, toolPort) {
    return server.api('PUT', '/api/v1/settings/mcp-servers', {
        manifest: { type: 'remote', name: TOOLS, url: `http://127.0.0.1:${toolPort}/mcp`, description: 'Files of the repository' },
    });
}

/**
 * The agent: the local model and the workspace tools, none of the features that need a service or another sandbox.
 * Without a context size TrueForge compacts at its own share of the one of the model provider, which follows the model
 */
export function agentSpec({ instructions, context = 0, maxTokens = 0, turns, approvals, interactive, servers = [] }) {
    const compaction = { enabled: true };
    if (context > 0) {
        // before the input and the answer together exceed the context
        const value = Math.floor((context - outputTokens(context, maxTokens)) * 0.85);
        if (value > 0)
            compaction.trigger = { type: 'input_tokens', value };
    }
    return {
        model: { type: 'fixed', name: MODEL },
        instructions,
        mcp_servers: [{ name: TOOLS, enable_tools: ['@all'], require_approval_for_tools: approvals, preload: true }, ...servers],
        config: {
            iteration_limit: turns,
            sandbox: { enabled: false },
            web_search: { enabled: false },
            memory: { enabled: false },
            dynamic_sub_agents: { enabled: interactive },
            ask_user_questions: { enabled: interactive },
            generative_ui: { enabled: interactive },
            context_management: { compaction, large_tool_response: { enabled: false } },
        },
    };
}

/** Calls 'stop' when standard input closes: the script outside went away */
export function watchStandardInput(stop) {
    process.stdin.on('data', () => {});
    process.stdin.on('end', stop);
    process.stdin.on('error', stop);
}
