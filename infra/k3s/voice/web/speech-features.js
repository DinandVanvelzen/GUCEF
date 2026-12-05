// Input features of the turn detection model (Smart Turn v3): the Whisper log mel spectrogram of the last 8 seconds
// of 16 kHz mono audio. Silence is added in front of shorter audio, the waveform is normalized to zero mean and unit
// variance, then a 400 point Hann window every 160 samples gives 80 Slaney mel bands up to 8 kHz.

const RATE = 16000;
const SAMPLES = 8 * RATE;
const N_FFT = 400;
const HOP = 160;
const BINS = N_FFT / 2 + 1;
export const MEL_BANDS = 80;
export const FRAMES = SAMPLES / HOP;

function hertzToMel(hertz) {
    return hertz < 1000 ? (3 * hertz) / 200 : 15 + Math.log(hertz / 1000) * (27 / Math.log(6.4));
}

function melToHertz(mel) {
    return mel < 15 ? (200 * mel) / 3 : 1000 * Math.exp((Math.log(6.4) / 27) * (mel - 15));
}

// for every band: the first bin with weight and the weights from there on
const filters = (() => {
    const low = hertzToMel(0);
    const high = hertzToMel(RATE / 2);
    const edges = [];
    for (let i = 0; i < MEL_BANDS + 2; ++i) {
        edges.push(melToHertz(low + ((high - low) * i) / (MEL_BANDS + 1)));
    }
    const result = [];
    for (let band = 0; band < MEL_BANDS; ++band) {
        const [left, center, right] = [edges[band], edges[band + 1], edges[band + 2]];
        const area = 2 / (right - left);
        let first = -1;
        const weights = [];
        for (let bin = 0; bin < BINS; ++bin) {
            const frequency = (bin * (RATE / 2)) / (BINS - 1);
            const weight = Math.max(0, Math.min((frequency - left) / (center - left), (right - frequency) / (right - center)));
            if (weight > 0) {
                if (first < 0) first = bin;
                weights[bin - first] = weight * area;
            }
        }
        result.push({ first: Math.max(first, 0), weights: Float64Array.from(weights, (w) => w || 0) });
    }
    return result;
})();

const hann = Float64Array.from({ length: N_FFT }, (_, i) => 0.5 - 0.5 * Math.cos((2 * Math.PI * i) / N_FFT));
const cosine = Float64Array.from({ length: N_FFT }, (_, i) => Math.cos((2 * Math.PI * i) / N_FFT));
const sine = Float64Array.from({ length: N_FFT }, (_, i) => -Math.sin((2 * Math.PI * i) / N_FFT));

// Mixed radix FFT of a real signal of N_FFT samples: splits by the smallest factor down to length 1.
function fft(input, offset, stride, length, outRe, outIm, outOffset, scratch) {
    if (length === 1) {
        outRe[outOffset] = input[offset];
        outIm[outOffset] = 0;
        return;
    }
    const radix = length % 2 === 0 ? 2 : length % 5 === 0 ? 5 : length;
    const part = length / radix;
    for (let r = 0; r < radix; ++r) {
        fft(input, offset + r * stride, stride * radix, part, outRe, outIm, outOffset + r * part, scratch);
    }
    const step = N_FFT / length;
    const { re, im } = scratch;
    for (let k = 0; k < part; ++k) {
        for (let r = 0; r < radix; ++r) {
            re[r] = outRe[outOffset + r * part + k];
            im[r] = outIm[outOffset + r * part + k];
        }
        for (let q = 0; q < radix; ++q) {
            const index = k + q * part;
            let sumRe = 0;
            let sumIm = 0;
            for (let r = 0; r < radix; ++r) {
                const t = ((r * index) % length) * step;
                sumRe += re[r] * cosine[t] - im[r] * sine[t];
                sumIm += re[r] * sine[t] + im[r] * cosine[t];
            }
            outRe[outOffset + q * part + k] = sumRe;
            outIm[outOffset + q * part + k] = sumIm;
        }
    }
}

// audio: Float32Array at 16 kHz. Returns a Float32Array of MEL_BANDS x FRAMES, band by band.
export function turnFeatures(audio) {
    const signal = new Float64Array(SAMPLES);
    const used = audio.length > SAMPLES ? audio.subarray(audio.length - SAMPLES) : audio;
    signal.set(used, SAMPLES - used.length);
    let mean = 0;
    for (let i = 0; i < SAMPLES; ++i) mean += signal[i];
    mean /= SAMPLES;
    let variance = 0;
    for (let i = 0; i < SAMPLES; ++i) variance += (signal[i] - mean) ** 2;
    variance /= SAMPLES;
    const scale = 1 / Math.sqrt(variance + 1e-7);

    const pad = N_FFT / 2;
    const padded = new Float64Array(SAMPLES + N_FFT);
    for (let i = 0; i < SAMPLES; ++i) padded[pad + i] = (signal[i] - mean) * scale;
    for (let i = 1; i <= pad; ++i) {
        padded[pad - i] = padded[pad + i];
        padded[pad + SAMPLES - 1 + i] = padded[pad + SAMPLES - 1 - i];
    }

    const features = new Float32Array(MEL_BANDS * FRAMES);
    const frame = new Float64Array(N_FFT);
    const re = new Float64Array(N_FFT);
    const im = new Float64Array(N_FFT);
    const power = new Float64Array(BINS);
    const scratch = { re: new Float64Array(N_FFT), im: new Float64Array(N_FFT) };
    let previousKey = null;
    let previousColumn = null;
    let maximum = -Infinity;
    for (let f = 0; f < FRAMES; ++f) {
        const start = f * HOP;
        // the frames of the silence in front are all the same: computed once
        let constant = true;
        for (let i = 1; i < N_FFT; ++i) {
            if (padded[start + i] !== padded[start]) {
                constant = false;
                break;
            }
        }
        let column;
        if (constant && previousKey === padded[start]) {
            column = previousColumn;
        } else {
            for (let i = 0; i < N_FFT; ++i) frame[i] = padded[start + i] * hann[i];
            fft(frame, 0, 1, N_FFT, re, im, 0, scratch);
            for (let bin = 0; bin < BINS; ++bin) power[bin] = re[bin] * re[bin] + im[bin] * im[bin];
            column = new Float64Array(MEL_BANDS);
            for (let band = 0; band < MEL_BANDS; ++band) {
                const { first, weights } = filters[band];
                let energy = 0;
                for (let i = 0; i < weights.length; ++i) energy += weights[i] * power[first + i];
                column[band] = Math.log10(Math.max(1e-10, energy));
            }
            previousKey = constant ? padded[start] : null;
            previousColumn = column;
        }
        for (let band = 0; band < MEL_BANDS; ++band) {
            features[band * FRAMES + f] = column[band];
            if (column[band] > maximum) maximum = column[band];
        }
    }
    for (let i = 0; i < features.length; ++i) {
        features[i] = (Math.max(features[i], maximum - 8) + 4) / 4;
    }
    return features;
}
