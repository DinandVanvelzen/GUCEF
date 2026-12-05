// One conversation: what was heard goes to the language model, its answer is spoken sentence by sentence while it
// is still being written. An interruption stops both; the history keeps what was actually said.

import * as services from "./services.js";
import { SentenceSplitter, voiceLanguage } from "./text.js";

export class Player {
    constructor(context, lead = 0.08) {
        this.context = context;
        this.lead = lead;
        this.until = 0;
        this.sources = new Set();
    }

    isAudible() {
        return this.until > this.context.currentTime;
    }

    // queues a block; returns when it will be heard, in the time of performance.now()
    play(samples, rate) {
        const buffer = this.context.createBuffer(1, samples.length, rate);
        buffer.copyToChannel(samples, 0);
        const source = this.context.createBufferSource();
        source.buffer = buffer;
        source.connect(this.context.destination);
        const now = this.context.currentTime;
        const start = this.until > now ? this.until : now + this.lead;
        source.start(start);
        this.until = start + buffer.duration;
        this.sources.add(source);
        source.onended = () => this.sources.delete(source);
        return performance.now() + (start - now) * 1000;
    }

    async drained(signal) {
        while (!signal.aborted && this.isAudible()) {
            await new Promise((resolve) => setTimeout(resolve, 50));
        }
    }

    stop() {
        for (const source of this.sources) source.stop();
        this.sources.clear();
        this.until = 0;
    }
}

export class Conversation {
    // view: heard(text), said(text, entry) -> entry, state(name), metrics(object), failed(error)
    constructor(config, model, player, view) {
        this.config = config;
        this.model = model;
        this.player = player;
        this.view = view;
        this.history = [];
        this.language = "";
        this.fixedLanguage = "";
        this.voice = null;
        this.current = null;
    }

    transcription(audio, signal) {
        const promise = services.transcribe(this.config, audio, this.fixedLanguage, this.language, signal);
        // a transcription that is dropped must not report its failure as unhandled
        promise.catch(() => {});
        return promise;
    }

    isBusy() {
        return this.current !== null;
    }

    // Stops the answer. Returns the audio of a turn that got no audible answer yet: it belongs to what comes next.
    interrupt() {
        const turn = this.current;
        if (!turn) return null;
        this.current = null;
        turn.abort.abort();
        this.player.stop();
        this.view.state("listening");
        if (!turn.firstAudioAt || turn.firstAudioAt > performance.now()) {
            if (turn.asked) this.history.pop();
            turn.entry?.remove();
            turn.userEntry?.remove();
            return turn.audio;
        }
        const heard = turn.pieces.filter((p) => p.startsAt <= performance.now()).map((p) => p.text).join(" ");
        this.history.push({ role: "assistant", content: `${heard} ... (interrupted)` });
        this.view.said(`${heard} ...`, turn.entry);
        return null;
    }

    // a turn from the microphone (audio) or typed text
    async respond({ audio = null, speculation = null, speechEndedAt = performance.now(), reason = "typed", probability = null,
        detectorMs = undefined, text = "" }) {
        this.interrupt();
        const turn = { abort: new AbortController(), audio, pieces: [], firstAudioAt: 0, asked: false, entry: null, userEntry: null };
        const signal = turn.abort.signal;
        const metrics = { reason, turnProbability: probability, detectorMs, endpointMs: Math.round(performance.now() - speechEndedAt) };
        const since = () => Math.round(performance.now() - speechEndedAt);
        this.current = turn;
        this.view.state("thinking");
        try {
            let language = this.fixedLanguage || this.language;
            if (audio) {
                const heard = await (speculation || this.transcription(audio, signal));
                if (signal.aborted) return;
                metrics.transcriptMs = since();
                text = heard.text;
                language = heard.language || language;
            }
            if (!text) return;
            this.language = language;
            turn.userEntry = this.view.heard(text);
            this.history.push({ role: "user", content: text });
            turn.asked = true;
            while (this.history.length > this.config.historyMessages) this.history.shift();

            const queue = [];
            let wake = () => {};
            let written = false;
            let full = "";
            const speakAll = async () => {
                const ttsLanguage = voiceLanguage(language, this.config.english);
                while (!signal.aborted) {
                    if (!queue.length) {
                        if (written) return;
                        await new Promise((resolve) => { wake = resolve; });
                        continue;
                    }
                    const sentence = queue.shift();
                    const piece = { text: sentence, startsAt: Infinity };
                    turn.pieces.push(piece);
                    metrics.firstSentenceMs ??= since();
                    for await (const block of services.speech(this.config, sentence, this.voice, ttsLanguage, signal)) {
                        if (signal.aborted) return;
                        metrics.firstSpeechByteMs ??= since();
                        const startsAt = this.player.play(block.samples, block.rate);
                        piece.startsAt = Math.min(piece.startsAt, startsAt);
                        if (!turn.firstAudioAt) {
                            turn.firstAudioAt = startsAt;
                            metrics.firstAudioMs = Math.round(startsAt - speechEndedAt);
                            metrics.outputLatencyMs = Math.round((this.player.context.outputLatency || 0) * 1000);
                            this.view.state("speaking");
                            this.view.metrics(metrics);
                        }
                    }
                }
            };
            const speaking = speakAll();
            speaking.catch(() => {});
            const splitter = new SentenceSplitter();
            const system = { role: "system", content: this.config.systemPrompt.replaceAll("{name}", this.config.name)
                .replaceAll("{date}", new Date().toDateString()) };
            try {
                for await (const delta of services.answer(this.config, this.model, [system, ...this.history], signal)) {
                    metrics.firstTokenMs ??= since();
                    full += delta;
                    turn.entry = this.view.said(full, turn.entry);
                    queue.push(...splitter.push(delta));
                    wake();
                }
                queue.push(...splitter.flush());
            } finally {
                written = true;
                wake();
            }
            await speaking;
            await this.player.drained(signal);
            if (!signal.aborted) {
                this.history.push({ role: "assistant", content: full });
                metrics.doneMs = since();
                this.view.metrics(metrics);
            }
        } catch (error) {
            if (!signal.aborted) {
                turn.abort.abort();
                this.player.stop();
                if (turn.asked) this.history.pop();
                this.view.failed(error);
            }
        } finally {
            if (this.current === turn) {
                this.current = null;
                this.view.state("listening");
            }
        }
    }
}
