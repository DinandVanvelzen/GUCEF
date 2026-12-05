// Audio worklet of the microphone: resamples what the browser records to 16 kHz mono and posts frames of 512 samples
// (32 ms, the window of the voice activity detector). Resampling here works in every browser, whatever rate the
// microphone has.

const TARGET = 16000;
const FRAME = 512;

class CaptureProcessor extends AudioWorkletProcessor {
    constructor() {
        super();
        this.ratio = sampleRate / TARGET;
        this.position = 0;
        this.sum = 0;
        this.count = 0;
        this.frame = new Float32Array(FRAME);
        this.filled = 0;
    }

    process(inputs) {
        const channel = inputs[0] && inputs[0][0];
        if (!channel) return true;
        // each output sample is the average of the input samples that fall in its period (a simple low pass)
        for (let i = 0; i < channel.length; ++i) {
            this.sum += channel[i];
            ++this.count;
            this.position += 1;
            while (this.position >= this.ratio) {
                this.position -= this.ratio;
                this.frame[this.filled++] = this.count ? this.sum / this.count : channel[i];
                this.sum = 0;
                this.count = 0;
                if (this.filled === FRAME) {
                    this.port.postMessage(this.frame, [this.frame.buffer]);
                    this.frame = new Float32Array(FRAME);
                    this.filled = 0;
                }
            }
        }
        return true;
    }
}

registerProcessor("capture", CaptureProcessor);
