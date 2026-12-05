// Tests of the logic of the page without a browser: node logic_test.mjs (node 20 or newer). No services needed.

import assert from "node:assert/strict";
import { Listener, join } from "../web/listener.js";
import { SentenceSplitter, languageCode, speakable, voiceLanguage } from "../web/text.js";
import { turnFeatures, FRAMES, MEL_BANDS } from "../web/speech-features.js";
import { Conversation } from "../web/conversation.js";
import { findVoice, transcribe, wavFile } from "../web/services.js";

let failed = 0;
async function test(name, body) {
    try {
        await body();
        console.log(`PASS ${name}`);
    } catch (error) {
        ++failed;
        console.log(`FAIL ${name}: ${error.stack}`);
    }
}

function split(text, size = 3) {
    const splitter = new SentenceSplitter();
    const pieces = [];
    for (let i = 0; i < text.length; i += size) pieces.push(...splitter.push(text.slice(i, i + size)));
    return [...pieces, ...splitter.flush()];
}

await test("sentences are cut as the stream arrives", () => {
    assert.deepEqual(split("Hello there. It is 3.5 degrees today! Anything else?"),
        ["Hello there.", "It is 3.5 degrees today!", "Anything else?"]);
    assert.deepEqual(split("Ask Dr. Smith, e.g. tomorrow. Done."), ["Ask Dr. Smith, e.g. tomorrow.", "Done."]);
});
await test("the first piece may end at a comma", () => {
    assert.deepEqual(split("Of course, I can help you with that question, here is what I think about it."),
        ["Of course, I can help you with that question,", "here is what I think about it."]);
});
await test("what cannot be read out is removed", () => {
    assert.equal(speakable("**Bold** and `code` \u{1F600} [a link](http://x)"), "Bold and code a link");
    assert.deepEqual(split("- one\n- two\n"), ["one", "two"]);
});
await test("languages", () => {
    assert.equal(languageCode("dutch"), "nl");
    assert.equal(voiceLanguage("en", "en_gb"), "en_gb");
    assert.equal(voiceLanguage("nl"), "nl");
});
await test("voices are found by name", () => {
    const speakers = [{ label: "Rupert", id: "a" }, { label: "family", id: "b" }];
    assert.equal(findVoice(speakers, "Family").id, "b");
    assert.equal(findVoice(speakers, "nobody").id, "a");
});
await test("wav file", async () => {
    const bytes = new Uint8Array(await wavFile(new Float32Array(160)).arrayBuffer());
    assert.equal(bytes.length, 44 + 320);
    assert.equal(String.fromCharCode(...bytes.slice(0, 4)), "RIFF");
});
await test("turn features have the shape of the model and are bounded", () => {
    const audio = Float32Array.from({ length: 16000 }, (_, i) => Math.sin(i / 3) * 0.3);
    const features = turnFeatures(audio);
    assert.equal(features.length, MEL_BANDS * FRAMES);
    assert.ok(features.every((v) => Number.isFinite(v)));
});

// a microphone whose frames carry their speech probability in the first sample
function run(script, complete, settings = {}) {
    const events = [];
    let audible = false;
    const listener = new Listener({ probability: async (f) => f[0], reset() {} },
        complete === null ? null : { complete: async () => complete },
        {
            isAudible: () => audible,
            speechStarted: () => { events.push("start"); return null; },
            speculate: () => { events.push("speculate"); return "s"; },
            turnEnded: (turn) => events.push(`end:${turn.reason}`),
            turnDropped: () => events.push("dropped"),
        }, settings);
    return (async () => {
        for (const [probability, count, isAudible] of script) {
            audible = !!isAudible;
            for (let i = 0; i < count; ++i) {
                await listener.push(new Float32Array(512).fill(probability));
                await new Promise((resolve) => setImmediate(resolve));
            }
        }
        return events;
    })();
}

await test("a complete turn ends at the first pause", async () => {
    assert.deepEqual(await run([[0, 20], [0.9, 30], [0.1, 10]], 0.9), ["start", "speculate", "end:complete"]);
});
await test("an incomplete turn waits for the long silence", async () => {
    assert.deepEqual(await run([[0.9, 30], [0.1, 60]], 0.1), ["start", "speculate", "end:silence"]);
});
await test("speech after a pause continues the turn", async () => {
    assert.deepEqual(await run([[0.9, 30], [0.1, 10], [0.9, 10], [0.1, 60]], 0.1),
        ["start", "speculate", "speculate", "end:silence"]);
});
await test("a click is not a turn", async () => {
    assert.deepEqual(await run([[0.9, 3], [0.1, 40]], 0.9), ["start", "dropped"]);
});
await test("while the assistant is audible only sustained speech interrupts", async () => {
    assert.deepEqual(await run([[0.9, 5, true], [0.1, 20, true]], 0.9), []);
    assert.deepEqual(await run([[0.6, 40, true]], 0.9), []);
    assert.deepEqual(await run([[0.9, 9, true]], 0.9), ["start"]);
});
await test("without a turn detector silence ends the turn", async () => {
    assert.deepEqual(await run([[0.9, 30], [0.1, 30]], null), ["start", "speculate", "end:silence"]);
});

// a conversation against made up services
function fakeServices({ transcript = "hello", pieces = ["Hi. ", "How are you?"], speechDelay = 0 } = {}) {
    const requests = [];
    globalThis.fetch = async (url, options = {}) => {
        requests.push({ url, body: options.body });
        const wait = (ms) => new Promise((resolve, reject) => {
            const timer = setTimeout(resolve, ms);
            options.signal?.addEventListener("abort", () => { clearTimeout(timer); reject(new Error("aborted")); });
        });
        if (url.includes("/stt/")) return new Response(JSON.stringify({ text: transcript, language: "en", segments: [{ text: transcript }] }));
        if (url.includes("/llm/")) {
            const lines = pieces.map((p) => `data: ${JSON.stringify({ choices: [{ delta: { content: p } }] })}\n\n`).join("");
            return new Response(`${lines}data: [DONE]\n\n`);
        }
        await wait(speechDelay);
        return new Response(new Uint8Array(new Float32Array(4410).buffer), { headers: { "X-Audio-Sample-Rate": "44100" } });
    };
    return requests;
}
function conversation() {
    const said = [];
    let until = 0;
    const player = {
        context: {},
        isAudible: () => performance.now() < until,
        play: (samples, rate) => { const start = Math.max(performance.now(), until); until = start + (samples.length / rate) * 1000; return start; },
        drained: async (signal) => { while (!signal.aborted && performance.now() < until) await new Promise((r) => setTimeout(r, 5)); },
        stop: () => { until = 0; },
    };
    const view = { heard: (t) => ({ remove() {}, t }), said: (t) => { said.push(t); return { remove() {} }; }, state() {}, metrics() {}, failed: (e) => { throw e; } };
    const config = { systemPrompt: "x {name} {date}", name: "J", historyMessages: 20, maxTokens: 10, llmExtra: {}, ttsExtra: {}, seed: 1, languages: ["en", "nl"], english: "en_gb", sttModel: "m" };
    return { c: new Conversation(config, "m", player, view), said };
}

await test("a turn is transcribed, answered and spoken sentence by sentence", async () => {
    const requests = fakeServices();
    const { c } = conversation();
    await c.respond({ audio: new Float32Array(16000) });
    assert.deepEqual(c.history.map((m) => m.role), ["user", "assistant"]);
    const spoken = requests.filter((r) => r.url.includes("/tts/")).map((r) => JSON.parse(r.body));
    assert.deepEqual(spoken.map((s) => s.input), ["Hi.", "How are you?"]);
    assert.equal(spoken[0].language, "en_gb");
});
await test("a language nobody here speaks is tried in those that are", async () => {
    const asked = [];
    globalThis.fetch = async (url, options) => {
        const language = options.body.get("language") || "";
        asked.push(language);
        const confidence = { "": -1.0, en: -0.9, nl: -0.3 }[language];
        return new Response(JSON.stringify({ language: language || "af", segments: [{ text: `in ${language}`, avg_logprob: confidence }] }));
    };
    const result = await transcribe({ languages: ["en", "nl"], sttModel: "m" }, new Float32Array(100), "", "");
    assert.deepEqual(asked, ["", "en", "nl"]);
    assert.equal(result.language, "nl");
    assert.equal(result.text, "in nl");
});
await test("an interruption before anything was heard keeps the audio for the next turn", async () => {
    fakeServices({ speechDelay: 200 });
    const { c } = conversation();
    const audio = new Float32Array(16000);
    const answering = c.respond({ audio });
    await new Promise((r) => setTimeout(r, 40));
    assert.equal(c.interrupt(), audio);
    await answering;
    assert.deepEqual(c.history, []);
});
await test("an interruption while speaking keeps what was said", async () => {
    fakeServices();
    const { c } = conversation();
    const answering = c.respond({ text: "hello" });
    await new Promise((r) => setTimeout(r, 40));
    assert.equal(c.interrupt(), null);
    await answering;
    assert.equal(c.history.length, 2);
    assert.match(c.history[1].content, /^Hi\. .*interrupted/);
});
await test("frames join", () => assert.equal(join([new Float32Array(2), new Float32Array(3)]).length, 5));

process.exit(failed ? 1 : 0);
