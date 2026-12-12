"""One call whose conversation the chat hub owns: the bridge is a member of the LiveKit room of the MatrixRTC session and only
moves audio between it and the audio socket of the hub. Tools, memory, rules, !stop and the voice are the hub's."""

import asyncio
import logging
from typing import List, Optional

import numpy as np
from livekit import rtc

from .hubclient import HubAudioClient, HubError, SAMPLE_RATE

LOG = logging.getLogger("lk_bridge.hubcall")
# the audio of the bot that is queued at the SFU side: small, so that what the hub cuts off (!stop) stops soon
QUEUE_MS = 200


class HubCallSession:
    def __init__(self, config, http, room_id: str, caller: str):
        """caller: the Matrix id of the person, whose account the hub applies its rules for"""
        self._config = config
        self.room_id = room_id
        self._caller = caller
        self._hub = HubAudioClient(http, config.hub_url, config.hub_token, config.hub_bot or config.user,
                                   start_timeout=config.hub_start_timeout)
        self._room = rtc.Room()
        self._source = rtc.AudioSource(SAMPLE_RATE, 1, queue_size_ms=QUEUE_MS)
        self._tasks: List[asyncio.Task] = []
        self.over = asyncio.Event()

    async def start(self, token: str) -> None:
        # the hub first: when it says no there is no point in joining the room
        await self._hub.start(self._caller, self.room_id)
        try:
            self._room.on("track_subscribed", self._on_track_subscribed)
            self._room.on("disconnected", lambda *_: self.over.set())
            await self._room.connect(self._config.sfu_internal_url, token, options=rtc.RoomOptions(auto_subscribe=True))
            track = rtc.LocalAudioTrack.create_audio_track("bot-voice", self._source)
            await self._room.local_participant.publish_track(
                track, rtc.TrackPublishOptions(source=rtc.TrackSource.SOURCE_MICROPHONE))
        except BaseException:  # cancellation included: neither the hub call nor the room stays open
            await self._hub.close()
            await self._room.disconnect()
            raise
        self._tasks.append(asyncio.create_task(self._from_hub()))
        LOG.info("joined the LiveKit room of %s, the hub takes the call as %s", self.room_id, self._hub.call_id)

    def _on_track_subscribed(self, track, publication, participant) -> None:
        if track.kind != rtc.TrackKind.KIND_AUDIO:
            return
        LOG.info("hearing %s", participant.identity)
        self._tasks.append(asyncio.create_task(self._to_hub(track)))

    async def _to_hub(self, track) -> None:
        """The audio of the person goes to the hub as it comes, silence included: the hub finds the utterances."""
        stream = rtc.AudioStream(track, sample_rate=SAMPLE_RATE, num_channels=1)
        try:
            async for event in stream:
                await self._hub.send_audio(bytes(event.frame.data))
        except Exception:
            LOG.warning("the audio of the person could not be sent to the hub", exc_info=True)
            self.over.set()
        finally:
            await stream.aclose()

    async def _from_hub(self) -> None:
        """What the hub says: speech goes into the room, the rest tells the state of the call."""
        try:
            while not self.over.is_set():
                kind, payload = await self._hub.receive()
                if kind == "audio":
                    samples = np.frombuffer(payload, dtype=np.int16)
                    if samples.size:
                        await self._source.capture_frame(rtc.AudioFrame(samples.tobytes(), SAMPLE_RATE, 1, samples.size))
                elif kind == "ended":
                    LOG.info("the hub ended the call: %s", payload.get("reason", ""))
                    break
                elif kind == "closed":
                    LOG.info("the audio socket of the hub closed")
                    break
                elif kind == "error":
                    LOG.warning("the hub reports %s: %s", payload.get("code"), payload.get("message"))
                elif kind == "speaking":
                    LOG.debug("the bot %s", "speaks" if payload.get("active") else "is silent")
        except asyncio.CancelledError:
            raise
        except Exception:
            LOG.exception("the audio socket of the hub failed")
        finally:
            self.over.set()

    async def close(self) -> None:
        self.over.set()
        for task in self._tasks:
            task.cancel()
        await asyncio.gather(*self._tasks, return_exceptions=True)
        await self._hub.close()
        await self._room.disconnect()
