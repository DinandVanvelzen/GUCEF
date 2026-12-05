// Turn taking: cuts the microphone stream into turns of the speaker. The voice activity detector finds the speech;
// at a pause the turn detector decides whether the speaker is done or only thinking. A pause that stays ends the
// turn anyway. Speech that starts while the assistant is answering interrupts it.

export const RATE = 16000;
export const FRAME_MS = 32;

export const DEFAULTS = {
    startThreshold: 0.5,    // speech probability that starts a turn
    stopThreshold: 0.35,    // below it a frame counts as silence
    startFrames: 3,         // frames in a row that start a turn
    bargeThreshold: 0.7,    // the same while the assistant is audible: its own voice leaking back must not count
    bargeFrames: 8,
    preRollFrames: 15,      // audio kept from before the speech was noticed
    pauseFrames: 7,         // silence after which the turn detector is asked (224 ms)
    retryFrames: 20,        // asked a second time (640 ms)
    completeThreshold: 0.5,
    maxSilenceFrames: 56,   // silence that ends the turn whatever the detector says (1.8 s)
    minVoicedFrames: 6,     // less speech than this is a click or a cough
    maxFrames: 940,         // 30 s
};

export function join(frames) {
    const audio = new Float32Array(frames.reduce((sum, f) => sum + f.length, 0));
    let offset = 0;
    for (const frame of frames) {
        audio.set(frame, offset);
        offset += frame.length;
    }
    return audio;
}

export class Listener {
    // vad: { probability(frame), reset() }, turns: { complete(audio) } or null
    // handlers: isAudible(), speechStarted() -> audio to prepend or null, speculate(audio) -> anything,
    //           turnEnded({ audio, speculation, speechEndedAt, reason, probability }), turnDropped(audio)
    constructor(vad, turns, handlers, settings = {}, now = () => performance.now()) {
        this.vad = vad;
        this.turns = turns;
        this.handlers = handlers;
        this.settings = { ...DEFAULTS, ...settings };
        this.now = now;
        this.queue = Promise.resolve();
        this.preRoll = [];
        this.run = 0;
        this.utterance = null;
    }

    // frames of 512 samples at 16 kHz, in order
    push(frame) {
        const arrived = this.now();
        this.queue = this.queue.then(() => this.process(frame, arrived)).catch((error) => console.error(error));
        return this.queue;
    }

    reset() {
        this.utterance = null;
        this.preRoll = [];
        this.run = 0;
        this.vad.reset();
    }

    async process(frame, arrived) {
        const s = this.settings;
        const probability = await this.vad.probability(frame);
        const u = this.utterance;
        if (!u) {
            this.preRoll.push(frame);
            const audible = this.handlers.isAudible();
            this.run = probability >= (audible ? s.bargeThreshold : s.startThreshold) ? this.run + 1 : 0;
            const needed = audible ? s.bargeFrames : s.startFrames;
            while (this.preRoll.length > s.preRollFrames + needed) this.preRoll.shift();
            if (this.run >= needed) {
                const carried = this.handlers.speechStarted();
                const frames = carried ? [carried, ...this.preRoll] : [...this.preRoll];
                this.utterance = { frames, voiced: this.run, silence: 0, count: this.preRoll.length, carried: !!carried,
                    speculation: null, speechEndedAt: arrived, asked: 0 };
                this.preRoll = [];
                this.run = 0;
            }
            return;
        }
        u.frames.push(frame);
        ++u.count;
        if (probability >= s.stopThreshold) {
            if (probability >= s.startThreshold) ++u.voiced;
            u.silence = 0;
            u.speculation = null;
            u.speechEndedAt = arrived;
        } else {
            ++u.silence;
        }
        if (u.count >= s.maxFrames) {
            this.end(u, "length", null);
        } else if (u.silence >= s.maxSilenceFrames) {
            this.end(u, "silence", null);
        } else if (u.silence === s.pauseFrames || u.silence === s.retryFrames) {
            if (u.voiced < s.minVoicedFrames && !u.carried) {
                if (u.silence === s.retryFrames) {
                    this.utterance = null;
                    this.handlers.turnDropped(join(u.frames));
                }
                return;
            }
            const audio = join(u.frames);
            // work on what was said so far already; dropped when the speaker goes on
            if (u.silence === s.pauseFrames) u.speculation = this.handlers.speculate(audio);
            this.ask(u, audio);
        }
    }

    ask(u, audio) {
        if (!this.turns) {
            if (u.silence >= this.settings.retryFrames) this.end(u, "silence", null);
            return;
        }
        const heardUntil = u.speechEndedAt;
        const askedAt = this.now();
        // not part of the frame queue: the microphone is followed while the detector thinks
        Promise.resolve()
            .then(() => this.turns.complete(audio))
            .then((probability) => {
                u.detectorMs = Math.round(this.now() - askedAt);
                const unchanged = this.utterance === u && u.speechEndedAt === heardUntil && u.silence > 0;
                if (unchanged && probability > this.settings.completeThreshold) this.end(u, "complete", probability);
            })
            .catch((error) => console.error(error));
    }

    end(u, reason, probability) {
        this.utterance = null;
        this.vad.reset();
        const audio = join(u.frames);
        this.handlers.turnEnded({ audio, speculation: u.speculation, speechEndedAt: u.speechEndedAt, reason, probability, detectorMs: u.detectorMs });
    }
}
