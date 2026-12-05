/*
 * Runs one task with TrueForge inside the sandbox container of trueforge-agent.sh: starts TrueForge in its local mode
 * with a database that lives as long as the container, creates a session with an agent of its API and runs one turn.
 *
 * The state of the turn decides the exit code: 0 done with an answer, 1 failed (an error, a turn that waits for a
 * person, no answer, a stream that ends without a state), 2 turn limit, 124 time limit, 130 the caller went away.
 *
 * Environment: TF_SOCKET, TF_MODEL, TF_CONTEXT (tokens, optional), TF_ALLOW_SHELL, TF_MODE (optional: question, or task
 * for a task with the MCP tools of a profile in a scratch directory, without shell), TF_MAX_TURNS, TF_MAX_TOKENS
 * (optional), TF_TIME_LIMIT (seconds), TF_UMASK (octal), TF_WATCH_STDIN (true: end when standard input closes),
 * TF_MCP_SOCKET (optional: the gate to MCP servers of the host), TF_TASK_INSTRUCTIONS_FILE (task mode: a file whose
 * text is appended to the instructions), TF_PROFILE_TOOLS (task mode: false when the profile has no MCP tools, only
 * files), TF_FINAL_CHARS (task mode: the cap of the final answer).
 * Arguments: --task-file <path>, a file that holds the task (the way host.py passes it, so that the task is no
 * argument of a process), or the task itself. --selftest checks the image; --ui runs ui.mjs
 */
import fs from 'node:fs';
import { agentSpec, ask, configureHostServer, configureModel, configureTools, forwarder, forwardLlm, hostServer,
         hostServerSpec, listen, startTrueForge, streamTurn, TOOLS, watchStandardInput } from './harness.mjs';
import { createToolServer } from './tools.mjs';

const LINE_CHARS = 160;
const FINAL_CHARS = 4000;
const QUESTION_FINAL_CHARS = 6000;
const REPEAT_CALLS = 3;

const short = (value, limit = LINE_CHARS) => {
    const line = String(value).split(/\s+/).filter(Boolean).join(' ');
    return line.length <= limit ? line : line.slice(0, limit) + '...';
};
const say = (line) => process.stdout.write(line + '\n');

function instructions(root, shell) {
    return `You are a coding agent. The repository you work in is ${root}. Use the ${TOOLS} tools to read, search and change ` +
        'its files; their paths may be relative to the repository. Do the task you are given completely, without asking ' +
        'questions: nobody can answer them. You work in a sandbox without network access, and .git is read-only: do not commit. ' +
        (shell ? 'You can run shell commands with bash: build and test to check your work, and correct what fails. Build in ' +
                 'common/bin/SANDBOX_<target>, never in a build directory that exists already: what is there is not yours. '
               : 'You cannot run commands, so nothing gets built or tested: check your work by reading it, and say so. ') +
        `End with a short summary of what you changed${shell ? ' and how you checked it' : ''}.`;
}

function taskInstructions(root, extra, profileTools) {
    return `You carry out a task with the tools you are given. Your working directory is ${root}, a scratch ` +
        `directory: the ${TOOLS} tools read, search and write files there; their paths may be relative to it. ` +
        (profileTools
            ? `The tools of ${hostServer('profile')} are your source of information and the only way to act; each of ` +
              'them may be called a limited number of times, so plan your calls. '
            : '') +
        'When the task says the directory holds copies of repositories, those copies are yours to read and change: ' +
        'changes you make in them are kept for review by their owner, nothing is committed. ' +
        'You cannot run commands and have no network access. Do the task ' +
        'completely, without asking questions: nobody can answer them. Write your result, complete and self-contained, ' +
        'to report.md in the working directory, and end with a short summary of it.' +
        (extra && extra.trim() ? `\n\n${extra.trim()}` : '');
}

/** The text of a file the host put in the private directory of the run; '' for no path */
function readTextFile(path) {
    return path ? fs.readFileSync(path, 'utf8') : '';
}

function questionInstructions(root) {
    return `You answer a question about the files of the repository ${root}. Use the ${TOOLS} tools to search and read; ` +
        'you cannot change anything; their paths may be relative to the repository. Search before you read, and read ' +
        'what you cite. Answer briefly, in less than 5000 characters, with file:line for every statement. Do not guess: ' +
        'say what you could not find. ' +
        'Nobody can answer questions of yours. End with a line starting \'Not examined:\' that names what you did not ' +
        'look at.';
}

/**
 * Watches for a tool that keeps failing with the very same call.
 * @return (name, args, failure) => true when 'failure' is not null for the same call 'limit' times in a row
 */
export function createRepeatGuard(limit) {
    let previous = null;
    let streak = 0;
    return (name, args, failure) => {
        const call = JSON.stringify([name, args]);
        if (call !== previous) {
            previous = call;
            streak = 0;
        }
        if (!failure) {
            streak = 0;
            return false;
        }
        ++streak;
        return streak >= limit;
    };
}

/** Registers the MCP servers of the host that the task has, read-only ones. @return their entries for the agent */
async function hostServers(server, socketPath) {
    const answer = await ask(socketPath, '/servers');
    const offered = (answer?.servers || []).filter((entry) => entry.tools.length > 0);
    if (offered.length === 0) {
        say('No MCP server of the host answers: the task goes on without them.');
        return [];
    }
    const port = (await listen(forwarder({ path: socketPath }), 0, '127.0.0.1')).port;
    for (const entry of offered) {
        await configureHostServer(server, port, entry.name);
        say(`MCP server ${hostServer(entry.name)}: ${entry.tools.join(' ')}`);
    }
    // nobody can approve: the host offers read-only tools only, and whatever is marked otherwise pauses the turn
    // the server of a profile is approved by the operator: the gate marks it preapproved
    return offered.map((entry) => hostServerSpec(entry.name, entry.approval, entry.preapproved === true));
}

function callDescription(args) {
    return args.command || args.path || args.pattern || '';
}

function toolReport(name, args, failure) {
    const what = callDescription(args);
    let outcome = 'ok';
    if (failure !== null) {
        const lines = String(failure).split('\n').filter((line) => line.trim());
        outcome = 'failed: ' + short(lines[lines.length - 1] || '(no output)');
    }
    say(`> ${name} ${short(what)}: ${outcome}`);
}

/** The text of the content of a message */
function messageText(content) {
    if (typeof content === 'string')
        return content;
    if (Array.isArray(content))
        return content.map((part) => part.text || part.refusal || '').join('');
    return '';
}

/** What the events of the turn say about it. @return { code, answer, reason } */
export function conclude(state, paused) {
    if (paused && !state)
        return { code: 1, reason: 'it waits for a person (an approval, a question or a sign-in), and there is none' };
    if (!state)
        return { code: 1, reason: 'the stream of the turn ended without its result' };
    if (state.status === 'error') {
        const message = short(state.message || 'an error without a message', 500);
        if (/reached iteration limit/i.test(message))
            return { code: 2, reason: message };
        return { code: 1, reason: message };
    }
    if (state.status === 'cancelled')
        return { code: state.reason === 'server-execution-timeout' ? 124 : 1, reason: `the turn was cancelled (${state.reason})` };
    if (state.status !== 'done')
        return { code: 1, reason: `the turn ended in the state ${state.status}` };
    if (Array.isArray(state.required_actions) && state.required_actions.length > 0)
        return { code: 1, reason: 'the turn left actions open that need a person' };
    const output = state.output || {};
    const answer = messageText(output.content).trim();
    if (output.finish_reason && output.finish_reason !== 'stop')
        return { code: 1, answer, reason: `the model did not finish its answer (${output.finish_reason})` };
    if (!answer)
        return { code: 1, reason: output.refusal ? 'the model refused: ' + short(output.refusal, 500) : 'the model gave no final answer' };
    return { code: 0, answer };
}

async function runTask(task) {
    const env = process.env;
    if (env.TF_UMASK)
        process.umask(parseInt(env.TF_UMASK, 8));       // files in the working directory as the user makes them
    const mode = (env.TF_MODE || '').toLowerCase();
    const question = mode === 'question';
    const taskMode = mode === 'task';
    const shell = !taskMode && (env.TF_ALLOW_SHELL || '').toLowerCase() === 'true';
    const limit = Number(env.TF_TIME_LIMIT) || 1800;
    const context = Number(env.TF_CONTEXT) || 0;
    const maxTokens = Number(env.TF_MAX_TOKENS) || 0;
    const root = fs.realpathSync(process.cwd());

    let server = null;
    let finished = false;
    const end = (code) => {
        // ending this process ends the container, with whatever still runs in it
        finished = true;
        if (server)
            server.kill();
        process.stdout.write('', () => process.exit(code));
    };
    const stop = (code, why) => {
        if (!finished) {
            say(why);
            end(code);
        }
    };
    process.on('SIGTERM', () => stop(130, 'Stopped.'));
    setTimeout(() => stop(124, `Stopped at the time limit of ${limit} s.`), limit * 1000);
    if (env.TF_WATCH_STDIN === 'true')
        watchStandardInput(() => stop(130, 'Stopped: the caller went away.'));

    let state = null;
    let paused = false;
    let toolCalls = 0;
    const repeated = createRepeatGuard(REPEAT_CALLS);
    try {
        const llmPort = await forwardLlm(env.TF_SOCKET);
        const tools = createToolServer({ root, shell, readOnly: question, called: (name, args, failure) => {
            ++toolCalls;
            toolReport(name, args, failure);
            if (repeated(name, args, failure))
                stop(1, short('Stopped: the same tool call failed three times in a row: ' +
                              `${name} ${callDescription(args)}`));
        } });
        const toolPort = (await listen(tools, 0, '127.0.0.1')).port;
        server = await startTrueForge({ home: '/agent-home/trueforge', database: '/agent-home/trueforge/db.sqlite', seconds: limit });
        await configureModel(server, { llmPort, model: env.TF_MODEL || 'local', context, maxTokens });
        await configureTools(server, toolPort);
        const servers = env.TF_MCP_SOCKET ? await hostServers(server, env.TF_MCP_SOCKET) : [];
        const text = question ? questionInstructions(root)
            : taskMode ? taskInstructions(root, readTextFile(env.TF_TASK_INSTRUCTIONS_FILE), env.TF_PROFILE_TOOLS !== 'false')
                : instructions(root, shell);
        const spec = agentSpec({ instructions: text,
                                 context, maxTokens, turns: Math.min(Math.max(Number(env.TF_MAX_TURNS) || 50, 1), 1024),
                                 approvals: [], interactive: false, servers });
        const session = (await server.api('POST', '/api/v1/sessions', { agent: { spec } })).data;
        await new Promise((resolve, reject) => {
            server.exited.then((code) => reject(new Error(`TrueForge ended during the task (${code})`)));
            streamTurn(server.port, session.id, task, (event) => {
                if (event.type === 'turn.done') {
                    state = event.state;
                    resolve();
                } else if (event.type === 'turn.update' && event.state?.status === 'paused') {
                    paused = true;
                    resolve();                          // it would stay open for an answer that never comes
                }
            }).then(resolve, reject);
        });
    } catch (error) {
        if (finished)
            return;
        say(`TrueForge failed: ${short(error.message, 500)}`);
        if (server)
            say(server.tail().split('\n').slice(-8).map((line) => short(line, 300)).join('\n'));
        end(1);
        return;
    }
    if (finished)
        return;
    const result = conclude(state, paused);
    if (result.answer) {
        const cap = question ? QUESTION_FINAL_CHARS : taskMode ? Number(env.TF_FINAL_CHARS) || FINAL_CHARS : FINAL_CHARS;
        const answer = result.answer.length <= cap ? result.answer : `${result.answer.slice(0, cap)}\n[...]`;
        say(question ? `\n=== ANSWER ===\n${answer}` : `\n${answer}`);
    }
    if (result.code === 2)
        say(`TrueForge stopped at the turn limit before it was done (${toolCalls} tool calls).`);
    else if (result.code !== 0)
        say(`TrueForge failed: ${result.reason}`);
    end(result.code);
}

/** The image holds a TrueForge that starts and accepts what this client configures */
async function selfTest() {
    const root = fs.mkdtempSync('/tmp/selftest-');
    const tools = createToolServer({ root, shell: true });
    const toolPort = (await listen(tools, 0, '127.0.0.1')).port;
    const server = await startTrueForge({ home: '/agent-home/trueforge', database: '/agent-home/trueforge/db.sqlite', seconds: 60 });
    try {
        await configureModel(server, { llmPort: 9, model: 'selftest', context: 131072, maxTokens: 0 });
        await configureTools(server, toolPort);
        const listed = (await server.api('GET', `/api/v1/mcp-servers/${TOOLS}/tools`)).data.map((t) => t.name);
        for (const name of ['read_file', 'write_file', 'edit_file', 'glob', 'grep', 'bash']) {
            if (!listed.includes(name))
                throw new Error(`TrueForge does not list the tool ${name}`);
        }
        const spec = agentSpec({ instructions: 'selftest', context: 131072, maxTokens: 0, turns: 5, approvals: [], interactive: false });
        await server.api('POST', '/api/v1/sessions', { agent: { spec } });
        const capabilities = (await server.api('GET', '/api/v1/capabilities')).data;
        if (capabilities.sandbox?.enabled !== false)
            throw new Error('TrueForge has a sandbox of its own in this image, which this client does not restrict');
        for (const program of ['bash', 'grep']) {
            const result = await import('node:child_process').then((c) => c.spawnSync(program, ['--version']));
            if (result.status !== 0)
                throw new Error(`the image has no ${program}`);
        }
    } finally {
        server.kill();
        tools.close();
    }
}

const args = process.argv.slice(2);
if (args[0] === '--ui') {
    await (await import('./ui.mjs')).runUi();
} else if (args[0] === '--selftest') {
    selfTest().then(() => process.exit(0), (error) => {
        say(error.message);
        process.exit(1);
    });
} else {
    let task = '';
    try {
        task = args.length === 2 && args[0] === '--task-file' ? readTextFile(args[1]) : args.length === 1 ? args[0] : '';
    } catch (error) {
        say(`The task file cannot be read: ${error.message}`);
        process.exit(1);
    }
    if (!task.trim()) {
        say('usage: runner.mjs --task-file <path> | <task>');
        process.exit(1);
    }
    await runTask(task.trim());
}
