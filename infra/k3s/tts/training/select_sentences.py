"""Chooses phonetically diverse sentences out of a large list, one sentence per line.

    python3 select_sentences.py CORPUS OUT --hours 8 [--espeak-voice en-gb-x-rp] [--pool 30000]

Sentences with digits, abbreviations or unusual characters are left out: what a voice says for them is not certain
enough to check. From a random pool of the rest, those are taken first that add the most pairs of sounds (phonemes
from espeak-ng where piper is installed, letters otherwise) that are still rare in what has been taken. The order of
the result is that order, so any beginning of it is as diverse as it can be.
"""
import argparse, heapq, os, random, re, sys

CHARS_PER_SECOND = 14.0
ALLOWED = re.compile(r"^[A-Z][A-Za-z ,.'?!;:-]*[.?!]$")
REPLACE = {"‘": "'", "’": "'", "—": ", ", "–": ", ", "…": ".", " ": " "}


def clean(line, shortest=25, longest=160):
    """The sentence of a line if it can be used, else None."""
    for old, new in REPLACE.items():
        line = line.replace(old, new)
    line = " ".join(line.split())
    if not (shortest <= len(line) <= longest) or not ALLOWED.match(line):
        return None
    words = line.split()
    if len(words) < 5:
        return None
    # abbreviations and initials: read differently by different engines
    if any(len(w) > 1 and sum(c.isupper() for c in w) > 1 for w in words):
        return None
    if re.search(r"\b(Mr|Mrs|Ms|Dr|St|etc|vs|Prof|Rev|Col|Gen|Capt)\.", line) or re.search(r"\b[A-Z]\.", line):
        return None
    if line.startswith("'") or "''" in line or "--" in line or ".." in line:
        return None
    return line


def letter_units(sentence):
    return list(re.sub(r"[^a-z ,.?!]", "", sentence.lower()))


def phoneme_units(voice):
    try:
        from piper.phonemize_espeak import EspeakPhonemizer
    except ImportError:
        return None
    phonemizer = EspeakPhonemizer()
    return lambda sentence: [p for part in phonemizer.phonemize(voice, sentence) for p in part]


def pairs(units):
    padded = ["^"] + list(units) + ["$"]
    return set(zip(padded, padded[1:]))


def select(sentences, seconds, units, seed=1234):
    """Greedy choice up to about that many seconds of speech."""
    seen = {}
    features = [pairs(units(s)) for s in sentences]

    def gain(index):
        return sum(1.0 / (1 + seen.get(p, 0)) ** 2 for p in features[index]) / (20 + len(sentences[index]))

    # gains only fall, so a stale entry that is still the best after recounting is the best
    heap = [(-gain(i), i) for i in range(len(sentences))]
    heapq.heapify(heap)
    chosen, total = [], 0.0
    while heap and total < seconds:
        _, index = heapq.heappop(heap)
        now = gain(index)
        if heap and now < -heap[0][0] - 1e-12:
            heapq.heappush(heap, (-now, index))
            continue
        chosen.append(sentences[index])
        total += len(sentences[index]) / CHARS_PER_SECOND
        for p in features[index]:
            seen[p] = seen.get(p, 0) + 1
    return chosen


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("corpus")
    parser.add_argument("out")
    parser.add_argument("--hours", type=float, required=True)
    parser.add_argument("--espeak-voice", default="en-gb-x-rp")
    parser.add_argument("--pool", type=int, default=30000)
    parser.add_argument("--seed", type=int, default=1234)
    args = parser.parse_args()
    with open(args.corpus, encoding="utf-8") as source:
        usable = sorted({s for s in (clean(line) for line in source) if s})
    if not usable:
        sys.exit("no usable sentence in " + args.corpus)
    random.Random(args.seed).shuffle(usable)
    pool = usable[:max(args.pool, int(args.hours * 3600 / 3))]
    units = phoneme_units(args.espeak_voice)
    kind = "phoneme pairs" if units else "letter pairs"
    chosen = select(pool, args.hours * 3600, units or letter_units, args.seed)
    with open(args.out + ".tmp", "w", encoding="utf-8") as target:
        target.write("".join(s + "\n" for s in chosen))
    os.replace(args.out + ".tmp", args.out)
    print("%d sentences (about %.1f h of speech) of %d usable ones, chosen by %s"
          % (len(chosen), sum(map(len, chosen)) / CHARS_PER_SECOND / 3600, len(usable), kind))


if __name__ == "__main__":
    main()
