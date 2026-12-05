/*
 * The TrueForge chat UI in the container of trueforge-ui.sh: TrueForge in its local mode with its database in /data,
 * the workspace tools on /workspace, and the local model, which it keeps configured as the server outside reports it.
 * The UI and API are reachable through the unix socket TF_UI_SOCKET only; the script outside serves them.
 *
 * With TF_MCP_SOCKET, the gate of the script outside to the MCP servers of the host (sandbox/mcpgate.py), those servers
 * and the agent "local-operator", which uses them, are configured too.
 *
 * Environment: TF_SOCKET, TF_UI_SOCKET, TF_UI_PORT (the port the UI has outside), TF_ALLOW_SHELL, TF_MCP_SOCKET and
 * TF_MAX_TOKENS (optional), TF_WATCH_STDIN
 */
import fs from 'node:fs';
import { agentSpec, ask, configureHostServer, configureModel, configureTools, forwarder, forwardLlm, hostServer,
         hostServerSpec, listen, startTrueForge, TOOLS, watchStandardInput } from './harness.mjs';
import { createToolServer } from './tools.mjs';

const AGENT = 'local-assistant';
// the agent with the MCP tools of the host: kept as the host offers them, so changes made to it in the UI do not stay
const OPERATOR = 'local-operator';
const HOST_NAMES = ['llm', 'ci'];
const POLL_SECONDS = 15;

/**
 * Keeps the MCP servers of the host and the agent that uses them as the gate outside offers them. A server that does not
 * answer for a while (a restart, a model switch) keeps what it offered; one the host no longer configures is removed
 */
function hostServers(server, socketPath, port) {
    const known = new Map();
    let applied = null;
    return async () => {
        const answer = socketPath ? await ask(socketPath, '/servers') : { servers: [] };
        if (!answer)
            return;
        const configured = new Set(answer.servers.map((entry) => entry.name));
        for (const entry of answer.servers) {
            if (entry.tools.length > 0)
                known.set(entry.name, entry);
        }
        for (const name of [...known.keys()]) {
            if (!configured.has(name))
                known.delete(name);
        }
        const offered = HOST_NAMES.filter((name) => known.has(name)).map((name) => known.get(name));
        const state = JSON.stringify([...configured, offered]);
        if (state === applied)
            return;
        for (const entry of offered)
            await configureHostServer(server, port, entry.name);
        const existing = (await server.api('GET', '/api/v1/agents')).data.find((agent) => agent.name === OPERATOR);
        if (offered.length > 0) {
            const manifest = agentSpec({
                instructions: `You are a helpful assistant that operates this lab. The ${offered.map((e) => hostServer(e.name)).join(' and ')} ` +
                    'tools act on the host machine: their paths are paths of the host, which you cannot see otherwise. The ' +
                    `${TOOLS} tools work on a scratch directory of your own, not on the files of the host.`,
                turns: 100, approvals: ['@write', '@destructive'], interactive: true,
                servers: offered.map((entry) => hostServerSpec(entry.name, entry.approval)),
            });
            const description = 'The local model with the MCP tools of the host (managed: changes do not stay)';
            if (existing)
                await server.api('PUT', `/api/v1/agents/${encodeURIComponent(existing.id)}`, { description, manifest });
            else
                await server.api('POST', '/api/v1/agents', { name: OPERATOR, description, manifest });
        } else if (existing) {
            await server.api('DELETE', `/api/v1/agents/${encodeURIComponent(existing.id)}`);
        }
        const registered = (await server.api('GET', '/api/v1/settings/mcp-servers')).data.map((entry) => entry.name);
        for (const name of HOST_NAMES) {
            if (!configured.has(name) && registered.includes(hostServer(name))) {
                try {
                    await server.api('DELETE', `/api/v1/settings/mcp-servers/${hostServer(name)}`);
                } catch (error) {
                    console.log(`The MCP server ${hostServer(name)} stays, an agent still lists it: ${error.message}`);
                }
            }
        }
        applied = state;
        console.log(`MCP servers of the host: ${offered.map((e) => `${e.name} (${e.tools.join(' ')})`).join(', ') || 'none'}`);
    };
}

export async function runUi() {
    const env = process.env;
    const shell = (env.TF_ALLOW_SHELL || '').toLowerCase() === 'true';
    const maxTokens = Number(env.TF_MAX_TOKENS) || 0;
    let server = null;
    const end = (code) => {
        if (server)
            server.kill('SIGTERM');
        setTimeout(() => process.exit(code), 2000);
    };
    process.on('SIGTERM', () => end(0));
    if (env.TF_WATCH_STDIN === 'true')
        watchStandardInput(() => end(0));

    const llmPort = await forwardLlm(env.TF_SOCKET);
    const mcpPort = env.TF_MCP_SOCKET ? (await listen(forwarder({ path: env.TF_MCP_SOCKET }), 0, '127.0.0.1')).port : 0;
    fs.mkdirSync('/data/home', { recursive: true });
    const tools = createToolServer({
        root: fs.realpathSync('/workspace'), shell,
        called: (name, args, failure) => console.log(`tool ${name}: ${failure === null ? 'ok' : 'failed'}`),
    });
    const toolPort = (await listen(tools, 0, '127.0.0.1')).port;
    server = await startTrueForge({
        home: '/data/home', database: '/data/db.sqlite', port: Number(env.TF_UI_PORT), seconds: 3600, echo: true,
        extra: { ACCESS_LOGS: 'false' },
    });
    server.exited.then((code) => {
        console.log(`TrueForge ended (${code})`);
        process.exit(1);
    });
    await configureTools(server, toolPort);
    const syncHostServers = hostServers(server, env.TF_MCP_SOCKET, mcpPort);

    let modelReady = false;
    let configured = '';
    const refresh = async () => {
        const now = await ask(env.TF_SOCKET, '/model');
        if (!now || !now.model || JSON.stringify(now) === configured)
            return;
        try {
            const context = Number(now.context) || 0;
            // answers short enough that they fit beside a history TrueForge compacts only at 80% of the context
            const answer = maxTokens || (context > 0 ? Math.min(16384, Math.max(256, Math.floor(context * 0.15))) : 0);
            await configureModel(server, { llmPort, model: now.model, context, maxTokens: answer });
            const agents = (await server.api('GET', '/api/v1/agents')).data;
            if (!agents.some((agent) => agent.name === AGENT)) {
                // made once; later changes in the UI stay
                const manifest = agentSpec({
                    instructions: `You are a helpful assistant. The ${TOOLS} tools work on a scratch directory of your own, not on the ` +
                        'files of the user' + (shell ? '; bash runs commands there, without network access.' : '; you cannot run commands.'),
                    turns: 100, approvals: ['@write', '@destructive'], interactive: true,
                });
                await server.api('POST', '/api/v1/agents', { name: AGENT, description: 'The local model with a scratch workspace', manifest });
            }
            configured = JSON.stringify(now);
            modelReady = true;
            console.log(`Local model: ${now.model}, context ${now.context || 'unknown'}`);
        } catch (error) {
            console.log(`The local model could not be configured: ${error.message}`);
        }
    };
    let busy = false;
    const poll = async () => {
        if (busy)
            return;
        busy = true;
        try {
            await refresh();
            if (modelReady)             // agents name the model
                await syncHostServers();
        } catch (error) {
            console.log(`The MCP servers of the host could not be configured: ${error.message}`);
        } finally {
            busy = false;
        }
    };
    await poll();
    setInterval(poll, POLL_SECONDS * 1000);

    fs.rmSync(env.TF_UI_SOCKET, { force: true });
    await listen(forwarder({ host: '127.0.0.1', port: server.port }), env.TF_UI_SOCKET);
    fs.chmodSync(env.TF_UI_SOCKET, 0o600);
    console.log('TrueForge UI ready');
}
