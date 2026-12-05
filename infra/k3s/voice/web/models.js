// The two small models that run in the browser (onnxruntime-web, WebAssembly):
// Silero VAD says for every 32 ms whether somebody speaks, Smart Turn says at a pause whether the speaker is done.

import * as ort from "./vendor/ort.wasm.min.mjs";
import { turnFeatures, MEL_BANDS, FRAMES } from "./speech-features.js";

ort.env.wasm.wasmPaths = new URL("./vendor/", import.meta.url).href;
// threads need a cross origin isolated page; one thread is fast enough for these models
ort.env.wasm.numThreads = 1;

const FRAME = 512;
const CONTEXT = 64;

export class VoiceActivity {
    static async load() {
        return new VoiceActivity(await ort.InferenceSession.create("./vendor/silero_vad.onnx"));
    }

    constructor(session) {
        this.session = session;
        this.rate = new ort.Tensor("int64", BigInt64Array.from([16000n]), []);
        this.reset();
    }

    reset() {
        this.state = new ort.Tensor("float32", new Float32Array(2 * 128), [2, 1, 128]);
        this.context = new Float32Array(CONTEXT);
    }

    // probability that the frame of 512 samples at 16 kHz holds speech; frames have to come in order
    async probability(frame) {
        const input = new Float32Array(CONTEXT + FRAME);
        input.set(this.context);
        input.set(frame, CONTEXT);
        this.context = input.slice(FRAME);
        const result = await this.session.run({
            input: new ort.Tensor("float32", input, [1, input.length]),
            state: this.state,
            sr: this.rate,
        });
        this.state = result.stateN;
        return result.output.data[0];
    }
}

export class TurnDetector {
    static async load() {
        return new TurnDetector(await ort.InferenceSession.create("./vendor/smart-turn.onnx"));
    }

    constructor(session) {
        this.session = session;
    }

    // probability that the speaker of this audio (Float32Array, 16 kHz) is done
    async complete(audio) {
        const features = new ort.Tensor("float32", turnFeatures(audio), [1, MEL_BANDS, FRAMES]);
        const result = await this.session.run({ [this.session.inputNames[0]]: features });
        return result[this.session.outputNames[0]].data[0];
    }
}
