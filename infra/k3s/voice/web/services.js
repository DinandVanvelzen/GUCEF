// The three services behind the page, all through the same web server: speech to text (OpenAI transcription API),
// the language model (OpenAI chat completions, streamed) and the voice (ZONOS3 speech API, streamed PCM).
// Another way to answer (a speech to speech model, an agent) takes the place of the functions here.

import { RATE } from "./listener.js";
import { languageCode } from "./text.js";

export function wavFile(audio, rate = RATE) {
    const view = new DataView(new ArrayBuffer(44 + audio.length * 2));
    const tag = (offset, text) => [...text].forEach((c, i) => view.setUint8(offset + i, c.charCodeAt(0)));
    tag(0, "RIFF");
    view.setUint32(4, 36 + audio.length * 2, true);
    tag(8, "WAVEfmt ");
    view.setUint32(16, 16, true);
    view.setUint16(20, 1, true);
    view.setUint16(22, 1, true);
    view.setUint32(24, rate, true);
    view.setUint32(28, rate * 2, true);
    view.setUint16(32, 2, true);
    view.setUint16(34, 16, true);
    tag(36, "data");
    view.setUint32(40, audio.length * 2, true);
    for (let i = 0; i < audio.length; ++i) {
        view.setInt16(44 + i * 2, Math.max(-1, Math.min(1, audio[i])) * 32767, true);
    }
    return new Blob([view.buffer], { type: "audio/wav" });
}

async function expectOk(response, what) {
    if (!response.ok) {
        const detail = (await response.text().catch(() => "")).slice(0, 200);
        throw new Error(`${what}: HTTP ${response.status} ${detail}`);
    }
    return response;
}

async function transcribeOnce(config, audio, language, signal) {
    const form = new FormData();
    form.append("file", wavFile(audio), "turn.wav");
    form.append("model", config.sttModel);
    form.append("response_format", "verbose_json");
    form.append("temperature", "0");
    if (language) form.append("language", language);
    const response = await expectOk(await fetch("./stt/audio/transcriptions", { method: "POST", body: form, signal }), "speech to text");
    const result = await response.json();
    const segments = result.segments || [];
    // Whisper writes words for noise too; it says itself when that is likely
    const text = segments.length
        ? segments.filter((s) => !(s.no_speech_prob > 0.6 && s.avg_logprob < -0.7)).map((s) => s.text).join("").trim()
        : (result.text || "").trim();
    // how sure Whisper is of what it wrote, weighted by the length of the segments
    const length = segments.reduce((sum, s) => sum + s.text.length, 0);
    const confidence = length ? segments.reduce((sum, s) => sum + s.avg_logprob * s.text.length, 0) / length : -Infinity;
    return { text, language: languageCode(result.language), confidence };
}

// language: ISO 639-1, or "" to detect it among the languages of the configuration
export async function transcribe(config, audio, language, previous, signal) {
    const result = await transcribeOnce(config, audio, language, signal);
    if (language) return { text: result.text, language };
    const expected = config.languages || [];
    if (!expected.length || !result.language || expected.includes(result.language)) return result;
    // a short turn is easily taken for a language nobody here speaks: tried in each that is, the surest one counts
    const tries = await Promise.all(expected.map(async (code) => ({ ...(await transcribeOnce(config, audio, code, signal)), language: code })));
    return tries.reduce((best, next) => {
        const better = next.confidence > best.confidence || (next.confidence === best.confidence && next.language === previous);
        return better ? next : best;
    });
}

export async function languageModel(config) {
    if (config.llmModel) return config.llmModel;
    const response = await expectOk(await fetch("./llm/models"), "language model");
    return (await response.json()).data[0].id;
}

// yields the pieces of the answer as they are written
export async function* answer(config, model, messages, signal) {
    const response = await expectOk(await fetch("./llm/chat/completions", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ model, messages, stream: true, max_tokens: config.maxTokens, ...config.llmExtra }),
        signal,
    }), "language model");
    const reader = response.body.pipeThrough(new TextDecoderStream()).getReader();
    let pending = "";
    try {
        for (;;) {
            const { value, done } = await reader.read();
            if (done) return;
            pending += value;
            const lines = pending.split("\n");
            pending = lines.pop();
            for (const line of lines) {
                if (!line.startsWith("data:")) continue;
                const data = line.slice(5).trim();
                if (data === "[DONE]") return;
                const content = JSON.parse(data).choices?.[0]?.delta?.content;
                if (content) yield content;
            }
        }
    } finally {
        reader.cancel().catch(() => {});
    }
}

export async function voices() {
    const response = await expectOk(await fetch("./tts/v2/speakers"), "voice service");
    return (await response.json()).speakers;
}

// the voice with this name (the file name of its recording), else the first one whose name starts with it
export function findVoice(speakers, name) {
    // the voice service writes the '-' of a voice name as a space
    const plain = (text) => String(text || "").toLowerCase().replace(/-/g, " ");
    const wanted = plain(name);
    return speakers.find((s) => plain(s.label) === wanted)
        || speakers.find((s) => wanted && plain(s.label).startsWith(wanted))
        || speakers[0];
}

// yields Float32Array blocks of speech for the text, and their sample rate
export async function* speech(config, text, voice, language, signal) {
    const response = await expectOk(await fetch("./tts/v1/audio/speech", {
        method: "POST",
        headers: { "Content-Type": "application/json" },
        body: JSON.stringify({ model: "zonos3", input: text, voice, language, response_format: "pcm", seed: config.seed, ...config.ttsExtra }),
        signal,
    }), "voice service");
    const rate = Number(response.headers.get("X-Audio-Sample-Rate")) || 44100;
    const reader = response.body.getReader();
    let rest = new Uint8Array(0);
    try {
        for (;;) {
            const { value, done } = await reader.read();
            if (done) return;
            const bytes = new Uint8Array(rest.length + value.length);
            bytes.set(rest);
            bytes.set(value, rest.length);
            const usable = bytes.length - (bytes.length % 4);
            rest = bytes.slice(usable);
            if (usable) yield { samples: new Float32Array(bytes.buffer, 0, usable / 4), rate };
        }
    } finally {
        reader.cancel().catch(() => {});
    }
}
