"""One call: the bridge is a member of the LiveKit room of the MatrixRTC session, hears the person, and answers."""

import asyncio
import logging
from typing import List, Optional

import numpy as np
from livekit import rtc

from . import audio, speech

LOG = logging.getLogger("lk_bridge.call")
LISTEN_RATE = 16000
SPEAK_RATE = 48000
MAX_TURNS = 20
FRAME_MS = 20
# the utterances that wait for an answer; when the person talks faster than the bot answers the oldest are dropped
MAX_PENDING_UTTERANCES = 4


def offer_utterance(queue: "asyncio.Queue[np.ndarray]", utterance: np.ndarray) -> bool:
    """Queues the utterance; a full queue loses its oldest one. Returns False when one was dropped."""
    dropped = False
    while queue.full():
        queue.get_nowait()
        dropped = True
    queue.put_nowait(utterance)
    return not dropped


class Conversation:
    """The memory of one call: the system prompt and the last turns."""

    def __init__(self, system_prompt: str, max_turns: int = MAX_TURNS):
        self._system = {"role": "system", "content": system_prompt}
        self._turns: List[dict] = []
        self._max = max_turns

    def add_user(self, text: str) -> List[dict]:
        self._turns.append({"role": "user", "content": text})
        self._turns = self._turns[-self._max:]
        return [self._system] + self._turns

    def add_assistant(self, text: str) -> None:
        self._turns.append({"role": "assistant", "content": text})
        self._turns = self._turns[-self._max:]

    def drop_last_user(self) -> None:
        if self._turns and self._turns[-1]["role"] == "user":
            self._turns.pop()


class CallSession:
    def __init__(self, config, speech_client: speech.Speech, room_id: str, on_turn=None):
        """on_turn: optional coroutine function (heard, answer), called after each answer, to show the turn in the chat"""
        self._on_turn = on_turn
        self._config = config
        self._speech = speech_client
        self.room_id = room_id
        self._room = rtc.Room()
        self._source = rtc.AudioSource(SPEAK_RATE, 1, queue_size_ms=2000)
        self._segmenter = audio.Segmenter(LISTEN_RATE, config.vad_level, config.vad_silence_ms)
        self._conversation = Conversation(speech.fill_prompt(config.system_prompt, config.bot_name))
        self._tasks: List[asyncio.Task] = []
        self._speaking: Optional[asyncio.Task] = None
        self._utterances: "asyncio.Queue[np.ndarray]" = asyncio.Queue(maxsize=MAX_PENDING_UTTERANCES)
        self.over = asyncio.Event()

    async def start(self, token: str) -> None:
        self._room.on("track_subscribed", self._on_track_subscribed)
        self._room.on("disconnected", lambda *_: self.over.set())
        await self._room.connect(self._config.sfu_internal_url, token, options=rtc.RoomOptions(auto_subscribe=True))
        try:
            track = rtc.LocalAudioTrack.create_audio_track("bot-voice", self._source)
            await self._room.local_participant.publish_track(
                track, rtc.TrackPublishOptions(source=rtc.TrackSource.SOURCE_MICROPHONE))
        except BaseException:  # cancellation included: the bot does not stay in the room without a voice
            await self._room.disconnect()
            raise
        self._tasks.append(asyncio.create_task(self._answer_loop()))
        LOG.info("joined the LiveKit room of %s", self.room_id)

    def _on_track_subscribed(self, track, publication, participant) -> None:
        if track.kind != rtc.TrackKind.KIND_AUDIO:
            return
        LOG.info("hearing %s", participant.identity)
        self._tasks.append(asyncio.create_task(self._listen(track)))

    async def _listen(self, track) -> None:
        stream = rtc.AudioStream(track, sample_rate=LISTEN_RATE, num_channels=1)
        try:
            async for event in stream:
                frame = np.frombuffer(event.frame.data, dtype=np.int16)
                started, utterances = self._segmenter.feed(frame)
                if started:
                    self._interrupt()
                for utterance in utterances:
                    if not offer_utterance(self._utterances, utterance):
                        LOG.warning("the answers fall behind: the oldest utterance that waited is dropped")
        finally:
            await stream.aclose()

    def _interrupt(self) -> None:
        """The person speaks over the bot: it stops talking."""
        if self._speaking is not None and not self._speaking.done():
            self._speaking.cancel()
            self._source.clear_queue()

    async def _answer_loop(self) -> None:
        while not self.over.is_set():
            utterance = await self._utterances.get()
            try:
                text, language = await self._speech.transcribe(utterance, LISTEN_RATE)
                if not text:
                    continue
                LOG.info("heard %d characters", len(text))
                answer = await self._speech.chat(self._conversation.add_user(text))
                if not answer:
                    self._conversation.drop_last_user()
                    continue
                self._conversation.add_assistant(answer)
                if self._on_turn is not None:
                    try:
                        await self._on_turn(text, answer)
                    except Exception:  # the chat is a courtesy; the call goes on
                        LOG.warning("the turn could not be shown in the chat", exc_info=True)
                self._speaking = asyncio.create_task(self._say(answer, speech.tts_language(language, self._config.tts_english)))
                try:
                    await self._speaking
                except asyncio.CancelledError:
                    if self.over.is_set():
                        raise
            except asyncio.CancelledError:
                raise
            except Exception:  # one failed turn does not end the call
                LOG.exception("a turn of the call failed")

    async def _say(self, text: str, language: str) -> None:
        samples_per_frame = SPEAK_RATE * FRAME_MS // 1000
        pending = np.zeros(0, dtype=np.int16)
        async for chunk in self._speech.synthesize(text, language, SPEAK_RATE):
            pending = np.concatenate([pending, chunk])
            while pending.size >= samples_per_frame:
                await self._send_frame(pending[:samples_per_frame])
                pending = pending[samples_per_frame:]
        if pending.size:
            await self._send_frame(np.concatenate([pending, np.zeros(samples_per_frame - pending.size, dtype=np.int16)]))
        await self._source.wait_for_playout()

    async def _send_frame(self, samples: np.ndarray) -> None:
        frame = rtc.AudioFrame(samples.tobytes(), SPEAK_RATE, 1, samples.size)
        await self._source.capture_frame(frame)

    async def close(self) -> None:
        self.over.set()
        for task in self._tasks + ([self._speaking] if self._speaking else []):
            task.cancel()
        await asyncio.gather(*self._tasks, return_exceptions=True)
        await self._room.disconnect()
