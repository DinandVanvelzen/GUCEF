// The page: microphone, controls and what is shown.

import { Conversation, Player } from "./conversation.js";
import { Listener } from "./listener.js";
import { TurnDetector, VoiceActivity } from "./models.js";
import * as services from "./services.js";

const element = (id) => document.getElementById(id);

const view = {
    entry(who, text, existing) {
        const node = existing || element("log").appendChild(document.createElement("p"));
        node.className = who;
        node.textContent = text;
        node.scrollIntoView({ block: "end" });
        return node;
    },
    heard(text) {
        console.log(`HEARD ${JSON.stringify(text)}`);
        return this.entry("user", text);
    },
    said(text, existing) {
        return this.entry("assistant", text, existing);
    },
    state(name) {
        document.body.dataset.state = name;
        element("state").textContent = name;
        console.log(`STATE ${name}`);
    },
    metrics(m) {
        console.log(`METRICS ${JSON.stringify(m)}`);
        if (m.firstAudioMs !== undefined) {
            element("metrics").textContent = `end of speech to first audio ${m.firstAudioMs} ms`
                + (m.transcriptMs !== undefined ? ` (turn end ${m.endpointMs}, transcript ${m.transcriptMs}, first word ${m.firstTokenMs}, first sentence ${m.firstSentenceMs})` : "");
        }
    },
    failed(error) {
        console.error(error);
        this.entry("error", error.message);
    },
};

let running = null;

async function start() {
    if (!window.isSecureContext || !navigator.mediaDevices) {
        throw new Error("The browser gives the microphone only to pages opened over https or on localhost.");
    }
    view.state("loading");
    const config = await (await fetch("./config.json", { cache: "no-store" })).json();
    const stream = await navigator.mediaDevices.getUserMedia({
        audio: { channelCount: 1, echoCancellation: true, noiseSuppression: true, autoGainControl: true },
    });
    const context = new AudioContext();
    await context.resume();
    const [vad, turns, speakers, model] = await Promise.all([
        VoiceActivity.load(), TurnDetector.load(), services.voices(), services.languageModel(config),
        context.audioWorklet.addModule("./capture-worklet.js"),
    ]).then((results) => results.slice(0, 4));
    // the first run of a model is slower than the rest
    await turns.complete(new Float32Array(16000));

    const player = new Player(context);
    const conversation = new Conversation(config, model, player, view);

    const voiceSelect = element("voice");
    voiceSelect.replaceChildren(...speakers.map((s) => new Option(s.label, s.id)));
    voiceSelect.value = services.findVoice(speakers, config.voice).id;
    voiceSelect.onchange = () => { conversation.voice = voiceSelect.value; };
    conversation.voice = voiceSelect.value;
    element("language").onchange = (event) => { conversation.fixedLanguage = event.target.value; };
    conversation.fixedLanguage = element("language").value;

    const listener = new Listener(vad, turns, {
        isAudible: () => player.isAudible(),
        speechStarted: () => {
            const carried = conversation.interrupt();
            view.state("hearing");
            return carried;
        },
        speculate: (audio) => conversation.transcription(audio),
        turnEnded: (turn) => conversation.respond(turn),
        turnDropped: () => view.state("listening"),
    }, config.listener || {});

    const source = context.createMediaStreamSource(stream);
    const capture = new AudioWorkletNode(context, "capture", { numberOfOutputs: 0 });
    capture.port.onmessage = (event) => {
        if (!element("mute").checked) listener.push(event.data);
    };
    source.connect(capture);
    element("mute").onchange = () => listener.reset();
    running = { stream, context, conversation, listener };
    // a service that just started loads its model on the first request: now, not on the first turn
    conversation.transcription(new Float32Array(16000)).catch(() => {});
    element("start").textContent = "Stop";
    view.state("listening");
}

function stop() {
    running.conversation.interrupt();
    running.stream.getTracks().forEach((track) => track.stop());
    running.context.close();
    running = null;
    element("start").textContent = "Start";
    view.state("stopped");
}

element("start").onclick = async () => {
    element("start").disabled = true;
    try {
        if (running) stop();
        else await start();
    } catch (error) {
        view.failed(error);
        view.state("stopped");
    }
    element("start").disabled = false;
};

element("interrupt").onclick = () => running?.conversation.interrupt();

element("typed").onsubmit = (event) => {
    event.preventDefault();
    const text = element("text").value.trim();
    if (!text || !running) return;
    element("text").value = "";
    running.conversation.respond({ text });
};

document.addEventListener("keydown", (event) => {
    if (event.key === "Escape") running?.conversation.interrupt();
});
