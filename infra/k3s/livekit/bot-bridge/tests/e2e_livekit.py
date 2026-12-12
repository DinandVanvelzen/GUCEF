"""End to end against a real LiveKit server (not part of the unit tests; run by run-e2e.sh): a person publishes speech,
CallSession hears it, answers through fake speech services, and the person receives the answer."""

import asyncio
import os
import sys

import numpy as np
from aiohttp.test_utils import TestServer
from livekit import api, rtc

sys.path.insert(0, os.path.join(os.path.dirname(__file__)))
from test_bridge import FakeHub, FakeServer, make_config, tone  # noqa: E402

from lk_bridge import call, hubcall, speech  # noqa: E402

URL = os.environ.get("LIVEKIT_URL", "ws://livekit:7880")
KEY, SECRET = "devkey", "devsecret-devsecret-devsecret-0123"


def token(identity: str, room: str = "test-room") -> str:
    grants = api.VideoGrants(room_join=True, room=room, can_publish=True, can_subscribe=True)
    return api.AccessToken(KEY, SECRET).with_identity(identity).with_grants(grants).to_jwt()


async def standalone(lk_api) -> bool:
    fake = FakeServer()
    async with TestServer(fake.app) as server:
        import aiohttp
        cfg = make_config(str(server.make_url("")).rstrip("/"))
        cfg.sfu_internal_url = URL
        cfg.vad_silence_ms = 400
        async with aiohttp.ClientSession() as http:
            session = call.CallSession(cfg, speech.Speech(http, cfg), "!r:s")
            await session.start(token("bot"))

            person = rtc.Room()
            heard = {"frames": 0, "loud": 0}

            async def collect(track):
                async for event in rtc.AudioStream(track, sample_rate=48000, num_channels=1):
                    heard["frames"] += 1
                    data = np.frombuffer(event.frame.data, dtype=np.int16)
                    heard["loud"] += int(np.abs(data).max() > 0) if data.size else 0

            def on_track(track, publication, participant):
                if track.kind == rtc.TrackKind.KIND_AUDIO:
                    asyncio.create_task(collect(track))

            person.on("track_subscribed", on_track)
            await person.connect(URL, token("person"))
            source = rtc.AudioSource(16000, 1)
            await person.local_participant.publish_track(
                rtc.LocalAudioTrack.create_audio_track("mic", source),
                rtc.TrackPublishOptions(source=rtc.TrackSource.SOURCE_MICROPHONE))
            speech_samples = np.concatenate([tone(1200, 9000), np.zeros(16000, dtype=np.int16)])
            for i in range(0, speech_samples.size, 320):
                chunk = speech_samples[i:i + 320]
                await source.capture_frame(rtc.AudioFrame(chunk.tobytes(), 16000, 1, chunk.size))
            await asyncio.sleep(4)

            llm = [r for r in fake.requests if r[0] == "llm"]
            tts = [r for r in fake.requests if r[0] == "tts"]
            print("llm requests:", len(llm), "tts requests:", len(tts), "frames received by the person:", heard["frames"])
            await session.close()
            await person.disconnect()
            ok = len(llm) >= 1 and len(tts) >= 1 and heard["frames"] > 5
            print("standalone:", "OK" if ok else "FAILED")
            return ok


async def with_hub(lk_api) -> bool:
    """The bridge only moves audio: the person's speech reaches the audio socket of the hub, the hub's speech reaches the person,
    and the bridge calls no speech service of its own."""
    await lk_api.room.create_room(api.CreateRoomRequest(name="hub-room"))
    hub = FakeHub(reply_frames=100)
    fake = FakeServer()
    async with TestServer(hub.app) as hub_server, TestServer(fake.app) as server:
        import aiohttp
        cfg = make_config(str(server.make_url("")).rstrip("/"))
        cfg.sfu_internal_url = URL
        cfg.hub_url = str(hub_server.make_url("/call")).replace("http://", "ws://")
        cfg.hub_token = "hub-token"
        cfg.hub_bot = "jarvis"
        async with aiohttp.ClientSession() as http:
            session = hubcall.HubCallSession(cfg, http, "!r:s", "@alice:s")
            await session.start(token("bot", "hub-room"))

            person = rtc.Room()
            heard = {"frames": 0, "loud": 0}

            async def collect(track):
                async for event in rtc.AudioStream(track, sample_rate=48000, num_channels=1):
                    heard["frames"] += 1
                    data = np.frombuffer(event.frame.data, dtype=np.int16)
                    heard["loud"] += int(np.abs(data).max() > 0) if data.size else 0

            def on_track(track, publication, participant):
                if track.kind == rtc.TrackKind.KIND_AUDIO:
                    asyncio.create_task(collect(track))

            person.on("track_subscribed", on_track)
            await person.connect(URL, token("person", "hub-room"))
            source = rtc.AudioSource(16000, 1)
            await person.local_participant.publish_track(
                rtc.LocalAudioTrack.create_audio_track("mic", source),
                rtc.TrackPublishOptions(source=rtc.TrackSource.SOURCE_MICROPHONE))
            speech_samples = np.concatenate([tone(1200, 9000), np.zeros(16000, dtype=np.int16)])
            for i in range(0, speech_samples.size, 320):
                chunk = speech_samples[i:i + 320]
                await source.capture_frame(rtc.AudioFrame(chunk.tobytes(), 16000, 1, chunk.size))
            await asyncio.sleep(4)

            starts = [m for m in hub.messages if m["type"] == "start"]
            speech_requests = [r for r in fake.requests if r[0] in ("stt", "llm", "tts")]
            print("hub audio bytes:", hub.audio_bytes, "starts:", len(starts), "frames received by the person:", heard["frames"],
                  "speech service requests:", len(speech_requests))
            await session.close()
            await person.disconnect()
            await asyncio.sleep(0.2)
            ended = [m["type"] for m in hub.messages][-1:] == ["end"]
            ok = (len(starts) == 1 and starts[0]["user"] == "@alice:s" and hub.audio_bytes > 16000 and heard["frames"] > 20
                  and not speech_requests and ended)
            print("with hub:", "OK" if ok else "FAILED")
            return ok


async def main() -> int:
    lk_api = api.LiveKitAPI(URL.replace("ws://", "http://"), KEY, SECRET)
    await lk_api.room.create_room(api.CreateRoomRequest(name="test-room"))
    first = await standalone(lk_api)
    second = await with_hub(lk_api)
    await lk_api.aclose()
    ok = first and second
    print("E2E OK" if ok else "E2E FAILED")
    return 0 if ok else 1


sys.exit(asyncio.run(main()))
