"""The speech pipeline of a call over HTTP: speech to text (OpenAI style /audio/transcriptions: Speaches), the language
model (OpenAI style /chat/completions: llama-server and the like) and text to speech (/audio/speech of ../tts)."""

import datetime
import logging
from typing import AsyncIterator, List, Optional, Tuple

import aiohttp
import numpy as np

from . import audio

LOG = logging.getLogger("lk_bridge.speech")
TTS_SOURCE_RATE = 44100


def fill_prompt(template: str, name: str, today: Optional[datetime.date] = None) -> str:
    today = today or datetime.date.today()
    return template.replace("{name}", name).replace("{date}", today.isoformat())


def tts_language(spoken: str, english: str) -> str:
    """The language code the speech service reads numbers and dates with, for the language that was spoken."""
    spoken = (spoken or "").lower()
    if spoken.startswith("nl"):
        return "nl"
    if spoken.startswith("en") or not spoken:
        return english
    return spoken[:2]


class Speech:
    def __init__(self, session: aiohttp.ClientSession, config):
        self._session = session
        self._config = config
        self._voice_id: Optional[str] = None

    async def transcribe(self, samples16: np.ndarray, rate: int) -> Tuple[str, str]:
        """(text, language) of an utterance; the language is what the service detected, empty when it did not say."""
        form = aiohttp.FormData()
        form.add_field("file", audio.wav_bytes(samples16, rate), filename="speech.wav", content_type="audio/wav")
        form.add_field("model", self._config.stt_model)
        form.add_field("response_format", "verbose_json")
        if self._config.stt_language:
            form.add_field("language", self._config.stt_language)
        async with self._session.post(f"{self._config.stt_url}/audio/transcriptions", data=form,
                                      timeout=aiohttp.ClientTimeout(total=60)) as response:
            response.raise_for_status()
            body = await response.json(content_type=None)
        return str(body.get("text", "")).strip(), str(body.get("language", ""))

    async def chat(self, history: List[dict]) -> str:
        """The answer to a conversation: a system message first, then the turns."""
        payload = {"messages": history, "max_tokens": self._config.llm_max_tokens, "stream": False}
        if self._config.llm_model:
            payload["model"] = self._config.llm_model
        headers = {"Authorization": f"Bearer {self._config.llm_api_key}"} if self._config.llm_api_key else {}
        async with self._session.post(f"{self._config.llm_url}/chat/completions", json=payload, headers=headers,
                                      timeout=aiohttp.ClientTimeout(total=120)) as response:
            response.raise_for_status()
            body = await response.json(content_type=None)
        return str(body["choices"][0]["message"].get("content") or "").strip()

    async def _resolve_voice(self) -> str:
        """The id of the voice whose label is the configured name; the name itself when the service lists no such voice."""
        if self._voice_id is not None:
            return self._voice_id
        base = self._config.tts_url.rsplit("/", 1)[0]
        wanted = self._config.tts_voice.casefold().replace("-", " ").replace("_", " ")
        self._voice_id = self._config.tts_voice
        try:
            async with self._session.get(f"{base}/v2/speakers", timeout=aiohttp.ClientTimeout(total=15)) as response:
                response.raise_for_status()
                body = await response.json(content_type=None)
            for speaker in body.get("speakers", []):
                label = str(speaker.get("label", "")).casefold().replace("-", " ").replace("_", " ")
                if label == wanted and speaker.get("id"):
                    self._voice_id = str(speaker["id"])
                    break
        except (aiohttp.ClientError, ValueError) as error:
            LOG.warning("the voice list of the speech service could not be read: %s", error)
        return self._voice_id

    async def synthesize(self, text: str, language: str, rate: int) -> AsyncIterator[np.ndarray]:
        """The speech for a text as int16 mono chunks at `rate`, as the service makes them (32 bit float PCM, 44.1 kHz)."""
        payload = {"model": self._config.tts_model, "input": text, "voice": await self._resolve_voice(),
                   "language": language, "response_format": "pcm"}
        leftover = b""
        async with self._session.post(f"{self._config.tts_url}/audio/speech", json=payload,
                                      timeout=aiohttp.ClientTimeout(total=120)) as response:
            response.raise_for_status()
            async for chunk in response.content.iter_chunked(16384):
                data = leftover + chunk
                usable = len(data) - len(data) % 4
                leftover = data[usable:]
                if usable:
                    floats = np.frombuffer(data[:usable], dtype="<f4")
                    yield audio.float_to_int16(audio.resample(floats, TTS_SOURCE_RATE, rate))
