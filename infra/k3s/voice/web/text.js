// Text handling between the language model and the voice: cutting the streamed answer into pieces that can be
// spoken, and removing what should not be read out loud.

const SENTENCE_END = /([.!?…]+["'”’)\]]*)(\s+)|\n+/g;
const CLAUSE_END = /([,;:—–])(\s+)/g;
const NOT_AN_END = /(?:^|\s)(?:[A-Za-z]|mr|mrs|ms|dr|prof|st|vs|etc|bv|bijv|nl|dhr|mevr|ca|nr|e\.g|i\.e)\.$/i;

export function speakable(text) {
    return text
        .replace(/```[\s\S]*?(```|$)/g, " ")
        .replace(/!?\[([^\]]*)\]\([^)]*\)/g, "$1")
        .replace(/^\s*(?:[-*+]|#{1,6}|>)\s+/gm, "")
        .replace(/[*_`#|~<>]+/g, "")
        .replace(/\p{Extended_Pictographic}|‍|️/gu, "")
        .replace(/\s+/g, " ")
        .trim();
}

export class SentenceSplitter {
    // firstClause: the first piece may end at a comma once it is this long, so the voice starts sooner
    constructor({ firstClause = 30, maximum = 280 } = {}) {
        this.firstClause = firstClause;
        this.maximum = maximum;
        this.buffer = "";
        this.emitted = 0;
    }

    // takes a piece of the stream, returns the pieces that are complete now
    push(piece) {
        this.buffer += piece;
        const ready = [];
        for (;;) {
            const cut = this.findCut();
            if (cut < 0) return ready;
            this.take(cut, ready);
        }
    }

    // the stream ended: whatever is left
    flush() {
        const ready = [];
        this.take(this.buffer.length, ready);
        return ready;
    }

    take(cut, ready) {
        const text = speakable(this.buffer.slice(0, cut));
        this.buffer = this.buffer.slice(cut);
        if (/[\p{L}\p{N}]/u.test(text)) {
            ready.push(text);
            ++this.emitted;
        }
    }

    findCut() {
        for (const match of this.buffer.matchAll(SENTENCE_END)) {
            const end = match.index + match[0].length;
            if (match[1] === "." && NOT_AN_END.test(this.buffer.slice(0, match.index + 1))) continue;
            // a number of a list ("1. ") stays with what follows
            if (match[1] === "." && /(^|\n)\s*\d+\.$/.test(this.buffer.slice(0, match.index + 1))) continue;
            return end;
        }
        if (this.emitted === 0) {
            for (const match of this.buffer.matchAll(CLAUSE_END)) {
                if (match.index >= this.firstClause) return match.index + match[0].length;
            }
        }
        if (this.buffer.length > this.maximum) {
            const space = this.buffer.lastIndexOf(" ", this.maximum);
            return space > 0 ? space + 1 : this.maximum;
        }
        return -1;
    }
}

// the language code of the speech service for an ISO 639-1 code or the language name a transcription reports
const VOICE_LANGUAGES = {
    en: "en_us", nl: "nl", de: "de", fr: "fr_fr", es: "es", it: "it", pt: "pt_br", pl: "pl", sv: "sv", da: "da",
    no: "no", fi: "fi", tr: "tr", ru: "ru", uk: "uk", ja: "ja", zh: "cmn", ko: "ko", ar: "ar", hi: "hi",
};
const LANGUAGE_NAMES = { english: "en", dutch: "nl", german: "de", french: "fr", spanish: "es", italian: "it" };

export function languageCode(reported) {
    if (!reported) return "";
    const value = String(reported).toLowerCase();
    return LANGUAGE_NAMES[value] || value.slice(0, 2);
}

export function voiceLanguage(code, english = "en_us") {
    if (code === "en") return english;
    return VOICE_LANGUAGES[code] || english;
}
