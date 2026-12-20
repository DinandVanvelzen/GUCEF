import asyncio
import json
import os
import tempfile
import unittest

import numpy as np
from aiohttp import web
from aiohttp.test_utils import TestServer

from lk_bridge import audio, config, hubclient, rtc_events, speech
from lk_bridge.call import Conversation
from lk_bridge.main import Bridge
from lk_bridge.matrix import MatrixClient, MatrixError

RATE = 16000


def tone(ms, amplitude=8000, rate=RATE):
    t = np.arange(rate * ms // 1000) / rate
    return (amplitude * np.sin(2 * np.pi * 440 * t)).astype(np.int16)


def silence(ms, rate=RATE):
    return np.zeros(rate * ms // 1000, dtype=np.int16)


def frames(samples, ms=20, rate=RATE):
    size = rate * ms // 1000
    return [samples[i:i + size] for i in range(0, len(samples), size)]


def run(coro):
    return asyncio.new_event_loop().run_until_complete(coro)


class SegmenterTest(unittest.TestCase):
    def feed_all(self, segmenter, samples):
        starts, utterances = 0, []
        for frame in frames(samples):
            started, done = segmenter.feed(frame)
            starts += started
            utterances += done
        return starts, utterances

    def test_one_utterance(self):
        seg = audio.Segmenter(RATE, silence_ms=500)
        starts, utterances = self.feed_all(seg, np.concatenate([silence(400), tone(1000), silence(800)]))
        self.assertEqual(starts, 1)
        self.assertEqual(len(utterances), 1)
        self.assertGreaterEqual(utterances[0].size, RATE)           # the speech and some of the surroundings
        self.assertFalse(seg.speaking)

    def test_two_utterances(self):
        seg = audio.Segmenter(RATE, silence_ms=500)
        _, utterances = self.feed_all(seg, np.concatenate([tone(600), silence(700), tone(600), silence(700)]))
        self.assertEqual(len(utterances), 2)

    def test_short_noise_is_dropped(self):
        seg = audio.Segmenter(RATE, silence_ms=500, min_ms=300)
        _, utterances = self.feed_all(seg, np.concatenate([tone(100), silence(800)]))
        self.assertEqual(utterances, [])

    def test_silence_gives_nothing(self):
        seg = audio.Segmenter(RATE)
        starts, utterances = self.feed_all(seg, silence(3000))
        self.assertEqual((starts, utterances), (0, []))

    def test_long_speech_is_cut(self):
        seg = audio.Segmenter(RATE, max_ms=2000)
        _, utterances = self.feed_all(seg, tone(2500))
        self.assertEqual(len(utterances), 1)

    def test_resample_length_and_wav(self):
        out = audio.resample(np.ones(44100, dtype=np.float32), 44100, 48000)
        self.assertEqual(out.size, 48000)
        wav = audio.wav_bytes(tone(100), RATE)
        self.assertEqual(wav[:4], b"RIFF")
        self.assertEqual(len(wav), 44 + RATE // 10 * 2)


class EventsTest(unittest.TestCase):
    def test_new_join(self):
        event = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {
            "slot_id": "m.call#room", "member": {"id": "x1", "membership": "join"}, "application": {"type": "m.call"}}}
        member = rtc_events.parse_member_event(event)
        self.assertTrue(member.joined)
        self.assertEqual((member.slot_id, member.member_id, member.legacy), ("m.call#room", "x1", False))

    def test_new_leave(self):
        event = {"type": "m.rtc.member", "sender": "@a:s", "content": {"slot_id": "m.call#room", "member": {"id": "x1", "membership": "leave"}}}
        self.assertFalse(rtc_events.parse_member_event(event).joined)

    def test_legacy_join_leave_and_expiry(self):
        join = {"type": "org.matrix.msc3401.call.member", "sender": "@a:s", "origin_server_ts": 1000,
                "content": {"application": "m.call", "device_id": "D", "expires": 5000}}
        self.assertTrue(rtc_events.parse_member_event(join, now_ms=2000).joined)
        self.assertFalse(rtc_events.parse_member_event(join, now_ms=999999).joined)
        leave = dict(join, content={})
        self.assertFalse(rtc_events.parse_member_event(leave).joined)

    def test_other_events_ignored(self):
        self.assertIsNone(rtc_events.parse_member_event({"type": "m.room.message", "sender": "@a:s", "content": {"body": "x"}}))

    def test_contents(self):
        content = rtc_events.build_member_content("m.call#room", "id1", "wss://h/livekit/sfu", "https://h/livekit/jwt")
        self.assertEqual(content["member"], {"id": "id1", "membership": "join"})
        self.assertEqual(content["application"], {"type": "m.call"})
        self.assertEqual(content["transports"]["published"][0]["type"], "livekit")
        self.assertEqual(content["sticky_key"], "id1")
        leave = rtc_events.build_leave_content("m.call#room", "id1")
        self.assertEqual(leave["member"]["membership"], "leave")
        legacy = rtc_events.build_legacy_content("!r:s", "DEV", "https://h/livekit/jwt")
        self.assertEqual(legacy["foci_preferred"][0]["livekit_alias"], "!r:s")
        self.assertNotEqual(rtc_events.new_member_id(), rtc_events.new_member_id())

    def test_sticky_section(self):
        self.assertEqual(rtc_events.sticky_events_of({"msc4354_sticky": {"events": [1]}}), [1])
        self.assertEqual(rtc_events.sticky_events_of({}), [])


class ConfigTest(unittest.TestCase):
    def test_load(self):
        raw = {"matrix": {"homeserverUrl": "http://synapse:8008/", "serverName": "s", "user": "jarvis", "passwordEnv": "PW"},
               "livekit": {"publicUrl": "wss://h/livekit/sfu", "jwtUrl": "https://h/livekit/jwt", "internalUrl": "ws://lk:7880"},
               "stt": {"baseUrl": "http://stt/v1/", "model": "m"}, "tts": {"baseUrl": "http://tts/v1", "voice": "Rupert"},
               "llm": {"baseUrl": "http://llm/v1", "systemPrompt": "You are {name}."}, "users": ["a"]}
        with tempfile.NamedTemporaryFile("w", suffix=".json", delete=False) as handle:
            json.dump(raw, handle)
        try:
            cfg = config.load(handle.name, {"PW": "secret"})
            self.assertEqual((cfg.homeserver_url, cfg.password, cfg.users, cfg.stt_url), ("http://synapse:8008", "secret", ["a"], "http://stt/v1"))
            with self.assertRaises(ValueError):
                config.load(handle.name, {})
        finally:
            os.unlink(handle.name)


class HubConfigTest(unittest.TestCase):
    RAW = {"matrix": {"homeserverUrl": "http://synapse:8008/", "serverName": "s", "user": "jarvis", "passwordEnv": "PW"},
           "livekit": {"publicUrl": "wss://h/livekit/sfu", "jwtUrl": "https://h/livekit/jwt", "internalUrl": "ws://lk:7880"},
           "hub": {"url": "ws://chat-hub:30511/call", "tokenEnv": "HUBTOKEN", "bot": "jarvis"}}

    def load(self, raw, environ):
        with tempfile.NamedTemporaryFile("w", suffix=".json", delete=False) as handle:
            json.dump(raw, handle)
        try:
            return config.load(handle.name, environ)
        finally:
            os.unlink(handle.name)

    def test_hub_needs_no_speech_services(self):
        cfg = self.load(self.RAW, {"PW": "secret", "HUBTOKEN": "tok"})
        self.assertEqual((cfg.hub_url, cfg.hub_token, cfg.hub_bot), ("ws://chat-hub:30511/call", "tok", "jarvis"))
        self.assertEqual(cfg.stt_url, "")

    def test_hub_token_is_required(self):
        with self.assertRaises(ValueError):
            self.load(self.RAW, {"PW": "secret"})

    def test_without_hub_the_speech_services_are_required(self):
        raw = {k: v for k, v in self.RAW.items() if k != "hub"}
        with self.assertRaises(KeyError):
            self.load(raw, {"PW": "secret"})


class ConversationTest(unittest.TestCase):
    def test_memory_is_bounded_and_prompt_filled(self):
        conv = Conversation("sys", max_turns=4)
        for i in range(6):
            messages = conv.add_user(f"q{i}")
            conv.add_assistant(f"a{i}")
        self.assertEqual(messages[0], {"role": "system", "content": "sys"})
        self.assertLessEqual(len(messages), 5)
        conv.add_user("x")
        conv.drop_last_user()
        self.assertEqual(speech.fill_prompt("I am {name}, {date}", "Jarvis", __import__("datetime").date(2026, 1, 2)), "I am Jarvis, 2026-01-02")
        self.assertEqual(speech.tts_language("nl", "en_gb"), "nl")
        self.assertEqual(speech.tts_language("en", "en_gb"), "en_gb")


def make_config(url):
    return config.Config(
        homeserver_url=url, server_name="s", user="jarvis", password="pw", sfu_public_url="wss://h/livekit/sfu",
        jwt_public_url="https://h/livekit/jwt", sfu_internal_url="ws://lk:7880", stt_url=url + "/stt", stt_model="m",
        stt_language="", tts_url=url + "/tts", tts_model="zonos3", tts_voice="Rupert", tts_english="en_gb",
        llm_url=url + "/llm", llm_model="", llm_api_key="", llm_max_tokens=100, system_prompt="p", bot_name="Jarvis")


class FakeServer:
    """Matrix, STT, LLM and TTS in one."""

    def __init__(self):
        self.requests = []
        self.token_status = 200
        self.member_send_status = 200
        app = web.Application()
        app.router.add_post("/_matrix/client/v3/login", self.login)
        app.router.add_get("/_matrix/client/v3/rooms/{room}/joined_members", self.members)
        app.router.add_post("/_matrix/client/v1/rtc/livekit/get_token", self.token)
        app.router.add_post("/_matrix/client/unstable/io.element.msc4195/rtc/livekit/get_token", self.token_unstable)
        app.router.add_put("/_matrix/client/v3/rooms/{room}/send/{type}/{txn}", self.send)
        app.router.add_post("/stt/audio/transcriptions", self.stt)
        app.router.add_post("/llm/chat/completions", self.llm)
        app.router.add_get("/v2/speakers", self.speakers)
        app.router.add_post("/tts/audio/speech", self.tts)
        self.app = app

    async def login(self, request):
        return web.json_response({"access_token": "t", "user_id": "@jarvis:s", "device_id": "D"})

    async def members(self, request):
        return web.json_response({"joined": {"@jarvis:s": {}, "@a:s": {}}})

    async def token(self, request):
        self.requests.append(("token", await request.json()))
        return web.json_response({"errcode": "M_UNRECOGNIZED"}, status=404) if self.token_status == 404 else web.json_response({"jwt": "J"})

    async def token_unstable(self, request):
        self.requests.append(("token-unstable", await request.json()))
        return web.json_response({"jwt": "JU"})

    async def send(self, request):
        self.requests.append(("send", request.match_info["type"], dict(request.query), await request.json()))
        if request.match_info["type"] != "m.room.message" and self.member_send_status != 200:
            return web.json_response({"errcode": "M_UNKNOWN"}, status=self.member_send_status)
        return web.json_response({"event_id": "$e"})

    async def stt(self, request):
        await request.post()
        return web.json_response({"text": " hello there ", "language": "nl"})

    async def llm(self, request):
        body = await request.json()
        self.requests.append(("llm", body))
        return web.json_response({"choices": [{"message": {"content": "Hi!"}}]})

    async def speakers(self, request):
        return web.json_response({"speakers": [{"id": "id-7", "label": "Rupert"}]})

    async def tts(self, request):
        body = await request.json()
        self.requests.append(("tts", body))
        data = np.zeros(4410, dtype="<f4").tobytes()            # 0.1 s at 44.1 kHz
        response = web.StreamResponse()
        await response.prepare(request)
        await response.write(data[:1001])                       # a chunk that cuts a sample in two
        await response.write(data[1001:])
        return response


class HttpTest(unittest.TestCase):
    def test_speech_pipeline_and_matrix(self):
        async def scenario():
            fake = FakeServer()
            async with TestServer(fake.app) as server:
                import aiohttp
                url = str(server.make_url("")).rstrip("/")
                cfg = make_config(url)
                async with aiohttp.ClientSession() as http:
                    sp = speech.Speech(http, cfg)
                    text, language = await sp.transcribe(tone(500), RATE)
                    self.assertEqual((text, language), ("hello there", "nl"))
                    self.assertEqual(await sp.chat([{"role": "user", "content": "x"}]), "Hi!")
                    chunks = [c async for c in sp.synthesize("hi", "en_gb", 48000)]
                    self.assertEqual(sum(c.size for c in chunks), 4800)
                    self.assertEqual([r for r in fake.requests if r[0] == "tts"][0][1]["voice"], "id-7")
                    client = MatrixClient(http, url)
                    await client.login("jarvis", "pw", "d")
                    self.assertEqual(client.user_id, "@jarvis:s")
                    self.assertEqual(await client.get_token("s", "wss://h", "!r:s", "m.call#room", "mid"), "J")
                    fake.token_status = 404
                    self.assertEqual(await client.get_token("s", "wss://h", "!r:s", "m.call#room", "mid"), "JU")
                    sent = [r for r in fake.requests if r[0] == "token"][0][1]
                    self.assertEqual(sent, {"server_name": "s", "url": "wss://h", "room_id": "!r:s", "slot_id": "m.call#room", "member_id": "mid"})
        run(scenario())


class FakeSession:
    def __init__(self, config, speech_client, room_id, on_turn=None, start_gate=None, start_error=None):
        """start_gate: an event start() waits for; start_error: an exception start() raises"""
        self.started_with = None
        self.on_turn = on_turn
        self.over = asyncio.Event()
        self.closed = False
        self.start_gate = start_gate
        self.start_error = start_error
        self.in_start = asyncio.Event()

    async def start(self, token):
        self.in_start.set()
        if self.start_gate is not None:
            await self.start_gate.wait()
        if self.start_error is not None:
            raise self.start_error
        self.started_with = token

    async def close(self):
        self.closed = True


class BridgeTest(unittest.TestCase):
    def test_call_flow(self):
        async def scenario():
            import aiohttp
            fake = FakeServer()
            sessions = []

            def factory(cfg, sp, room_id, on_turn):
                sessions.append(FakeSession(cfg, sp, room_id, on_turn))
                return sessions[-1]

            async with TestServer(fake.app) as server:
                async with aiohttp.ClientSession() as http:
                    bridge = Bridge(make_config(str(server.make_url("")).rstrip("/")), http, session_factory=factory)
                    await bridge._matrix.login("jarvis", "pw", "d")
                    join = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {
                        "slot_id": "m.call#room", "member": {"id": "x", "membership": "join"}, "application": {"type": "m.call"}}}
                    await bridge._on_event("!r:s", join)
                    for _ in range(50):
                        if "!r:s" in bridge._calls:
                            break
                        await asyncio.sleep(0.02)
                    self.assertIn("!r:s", bridge._calls)
                    self.assertEqual(sessions[0].started_with, "J")
                    await sessions[0].on_turn("hello", "hi there")
                    bodies = [r[3]["body"] for r in fake.requests if r[0] == "send" and r[1] == "m.room.message"]
                    self.assertEqual(bodies, ["I heard: hello", "hi there"])
                    sends = [r for r in fake.requests if r[0] == "send"]
                    self.assertEqual(sends[0][1], "org.matrix.msc4143.rtc.member")
                    self.assertIn("org.matrix.msc4354.sticky_duration_ms", sends[0][2])
                    self.assertEqual(sends[0][3]["member"]["membership"], "join")
                    # a second join event of the same call does not join again
                    await bridge._on_event("!r:s", join)
                    self.assertEqual(len(sessions), 1)
                    # the caller leaves
                    leave = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {"slot_id": "m.call#room", "member": {"id": "x", "membership": "leave"}}}
                    await bridge._on_event("!r:s", leave)
                    self.assertNotIn("!r:s", bridge._calls)
                    self.assertTrue(sessions[0].closed)
                    self.assertEqual([r for r in fake.requests if r[0] == "send"][-1][3]["member"]["membership"], "leave")
                    # own events and people who may not call are ignored
                    await bridge._on_event("!r:s", dict(join, sender="@jarvis:s"))
                    await bridge._on_event("!r:s", dict(join, sender="@x:other"))
                    await asyncio.sleep(0.1)
                    self.assertEqual(len(sessions), 1)
                    self.assertFalse(bridge.allowed("@x:other"))
                    self.assertTrue(bridge.allowed("@a:s"))
        run(scenario())


JOIN = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {
    "slot_id": "m.call#room", "member": {"id": "x", "membership": "join"}, "application": {"type": "m.call"}}}
LEAVE = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {
    "slot_id": "m.call#room", "member": {"id": "x", "membership": "leave"}}}


async def until(condition, tries=100):
    for _ in range(tries):
        if condition():
            return True
        await asyncio.sleep(0.02)
    return condition()


class BridgeFailureTest(unittest.TestCase):
    """Joins that do not finish leave nothing behind: no session, no call, no room in the joining state."""

    def scenario(self, body, **session_args):
        async def scenario():
            import aiohttp
            fake = FakeServer()
            sessions = []

            def factory(cfg, sp, room_id, on_turn):
                sessions.append(FakeSession(cfg, sp, room_id, on_turn, **session_args))
                return sessions[-1]

            async with TestServer(fake.app) as server:
                async with aiohttp.ClientSession() as http:
                    bridge = Bridge(make_config(str(server.make_url("")).rstrip("/")), http, session_factory=factory)
                    await bridge._matrix.login("jarvis", "pw", "d")
                    await body(bridge, fake, sessions)
                    self.assertTrue(await until(lambda: not bridge._tasks), "background tasks stay")
        run(scenario())

    def test_failed_announce_closes_the_session(self):
        async def body(bridge, fake, sessions):
            fake.member_send_status = 500
            await bridge._on_event("!r:s", JOIN)
            self.assertTrue(await until(lambda: "!r:s" not in bridge._joining))
            self.assertEqual(len(sessions), 1)
            self.assertTrue(sessions[0].closed)
            self.assertNotIn("!r:s", bridge._calls)
            # the member event that may have arrived is withdrawn
            self.assertEqual([r[3]["member"]["membership"] for r in fake.requests if r[0] == "send"], ["join", "leave"])
        self.scenario(body)

    def test_failed_start_leaves_the_joining_state(self):
        from lk_bridge.hubclient import HubError

        async def body(bridge, fake, sessions):
            await bridge._on_event("!r:s", JOIN)
            self.assertTrue(await until(lambda: "!r:s" not in bridge._joining))
            self.assertTrue(sessions[0].closed)
            self.assertNotIn("!r:s", bridge._calls)
            self.assertEqual([r for r in fake.requests if r[0] == "send"], [])
            # a new join event is tried again
            await bridge._on_event("!r:s", JOIN)
            self.assertTrue(await until(lambda: len(sessions) == 2 and "!r:s" not in bridge._joining))
        self.scenario(body, start_error=HubError("the hub did not take the call within 10 s"))

    def test_leave_during_the_join_aborts_it(self):
        gate = asyncio.Event()

        async def body(bridge, fake, sessions):
            await bridge._on_event("!r:s", JOIN)
            self.assertTrue(await until(lambda: sessions and sessions[0].in_start.is_set()))
            await bridge._on_event("!r:s", LEAVE)
            self.assertTrue(await until(lambda: "!r:s" not in bridge._joining))
            self.assertTrue(sessions[0].closed)
            self.assertNotIn("!r:s", bridge._calls)
            gate.set()
            await asyncio.sleep(0.05)
            self.assertNotIn("!r:s", bridge._calls)
            self.assertEqual([r for r in fake.requests if r[0] == "send"], [])
        self.scenario(body, start_gate=gate)

    def test_a_join_cancelled_before_it_started_does_not_block_the_next_call(self):
        async def body(bridge, fake, sessions):
            # an ended call in the history: join and leave reach the bridge before the join has run at all
            await bridge._on_event("!r:s", JOIN)
            await bridge._on_event("!r:s", LEAVE)
            self.assertTrue(await until(lambda: "!r:s" not in bridge._joining), "the room stays in the joining state")
            self.assertEqual(sessions, [])
            await bridge._on_event("!r:s", JOIN)
            self.assertTrue(await until(lambda: "!r:s" in bridge._calls), "the next call is not answered")
            await bridge._end_call("!r:s", "the test ends")
            sessions[0].over.set()
        self.scenario(body)

    def test_a_call_in_the_same_batch_as_an_ended_one_is_answered(self):
        async def body(bridge, fake, sessions):
            for event in (JOIN, LEAVE, LEAVE, JOIN):
                await bridge._on_event("!r:s", event)
            self.assertTrue(await until(lambda: "!r:s" in bridge._calls and "!r:s" not in bridge._joining), "the call is not answered")
            self.assertEqual(len(sessions), 1)
            await bridge._end_call("!r:s", "the test ends")
            sessions[0].over.set()
        self.scenario(body)

    def test_a_failing_background_task_is_logged_and_released(self):
        async def body(bridge, fake, sessions):
            async def fails():
                raise RuntimeError("boom")
            with self.assertLogs("lk_bridge", level="ERROR") as logs:
                bridge._spawn(fails(), "the test task")
                self.assertTrue(await until(lambda: not bridge._tasks))
            self.assertIn("the test task failed", logs.output[0])
        self.scenario(body)


class FakeRoom:
    """rtc.Room as far as the sessions use it; publishing the track fails."""

    def __init__(self):
        self.local_participant = self
        self.connected = False
        self.disconnected = False

    def on(self, *args):
        pass

    async def connect(self, *args, **kwargs):
        self.connected = True

    async def publish_track(self, *args, **kwargs):
        raise RuntimeError("publishing failed")

    async def disconnect(self):
        self.disconnected = True


class SessionStartTest(unittest.TestCase):
    def test_call_session_leaves_the_room_when_publishing_fails(self):
        async def scenario():
            from lk_bridge.call import CallSession
            session = CallSession(make_config("http://unused"), None, "!r:s")
            session._room = room = FakeRoom()
            with self.assertRaises(RuntimeError):
                await session.start("J")
            self.assertTrue(room.connected and room.disconnected)
        run(scenario())

    def test_hub_session_leaves_the_room_and_the_hub_when_publishing_fails(self):
        async def scenario():
            import aiohttp
            from lk_bridge.hubcall import HubCallSession
            hub = FakeHub()
            async with TestServer(hub.app) as server:
                async with aiohttp.ClientSession() as http:
                    cfg = make_config("http://unused")
                    cfg.hub_url, cfg.hub_token, cfg.hub_bot = str(server.make_url("/call")).replace("http://", "ws://"), "hub-token", "jarvis"
                    session = HubCallSession(cfg, http, "!r:s", "@a:s")
                    session._room = room = FakeRoom()
                    with self.assertRaises(RuntimeError):
                        await session.start("J")
                    self.assertTrue(room.connected and room.disconnected)
                    self.assertTrue(await until(lambda: [m["type"] for m in hub.messages] == ["start", "end"]))
        run(scenario())

    def test_pending_utterances_are_bounded(self):
        async def scenario():
            from lk_bridge.call import offer_utterance
            queue = asyncio.Queue(maxsize=2)
            self.assertTrue(offer_utterance(queue, np.array([1])))
            self.assertTrue(offer_utterance(queue, np.array([2])))
            self.assertFalse(offer_utterance(queue, np.array([3])))
            self.assertEqual([queue.get_nowait()[0] for _ in range(queue.qsize())], [2, 3])
        run(scenario())


class FakeHub:
    """The audio socket of the hub: checks the token and the sub protocol, takes the start, answers the first audio with speech."""

    def __init__(self, token="hub-token", reply_frames=3, silent=False):
        """silent: the start is never answered"""
        self.token = token
        self.silent = silent
        self.reply_frames = reply_frames
        self.authorizations = []
        self.messages = []
        self.audio_bytes = 0
        app = web.Application()
        app.router.add_get("/call", self.handler)
        self.app = app

    async def handler(self, request):
        self.authorizations.append(request.headers.get("Authorization"))
        if request.headers.get("Authorization") != f"Bearer {self.token}":
            return web.Response(status=401)
        ws = web.WebSocketResponse(protocols=(hubclient.SUB_PROTOCOL,))
        await ws.prepare(request)
        first_audio = True
        async for message in ws:
            if message.type == web.WSMsgType.BINARY:
                self.audio_bytes += len(message.data)
                if first_audio:
                    first_audio = False
                    await ws.send_str(json.dumps({"type": "speaking", "active": True}))
                    for _ in range(self.reply_frames):
                        await ws.send_bytes(b"\x10\x00" * 320)
                    await ws.send_str(json.dumps({"type": "speaking", "active": False}))
            elif message.type == web.WSMsgType.TEXT:
                body = json.loads(message.data)
                self.messages.append(body)
                if body["type"] == "start":
                    if self.silent:
                        pass
                    elif body["bot"] == "nobody":
                        await ws.send_str(json.dumps({"type": "error", "code": "unknown_bot", "message": "there is no such bot"}))
                        await ws.close()
                    else:
                        await ws.send_str(json.dumps({"type": "started", "call": "audio:1", "sampleRate": 16000, "format": "pcm_s16le"}))
                elif body["type"] == "end":
                    await ws.close()
        return ws


class HubClientTest(unittest.TestCase):
    def test_call_over_the_socket(self):
        async def scenario():
            import aiohttp
            hub = FakeHub()
            async with TestServer(hub.app) as server:
                url = str(server.make_url("/call")).replace("http://", "ws://")
                async with aiohttp.ClientSession() as http:
                    client = hubclient.HubAudioClient(http, url, "hub-token", "jarvis")
                    await client.start("@alice:s", "!room:s")
                    self.assertEqual(client.call_id, "audio:1")
                    self.assertEqual(hub.authorizations, ["Bearer hub-token"])
                    start = hub.messages[0]
                    self.assertEqual((start["bot"], start["user"], start["room"], start["sampleRate"]), ("jarvis", "@alice:s", "!room:s", 16000))
                    await client.send_audio(b"\x01\x00" * 320)
                    received = []
                    for _ in range(5):
                        received.append(await client.receive())
                    self.assertEqual([kind for kind, _ in received], ["speaking", "audio", "audio", "audio", "speaking"])
                    self.assertEqual(len(received[1][1]), 640)
                    self.assertFalse(client.speaking)
                    await client.interrupt()
                    await client.close()
                    await asyncio.sleep(0.05)
                    self.assertEqual([m["type"] for m in hub.messages], ["start", "interrupt", "end"])
                    self.assertEqual(hub.audio_bytes, 640)
        run(scenario())

    def test_refusals(self):
        async def scenario():
            import aiohttp
            hub = FakeHub()
            async with TestServer(hub.app) as server:
                url = str(server.make_url("/call")).replace("http://", "ws://")
                async with aiohttp.ClientSession() as http:
                    with self.assertRaises(hubclient.HubError) as wrong:
                        await hubclient.HubAudioClient(http, url, "wrong", "jarvis").start("@alice:s", "!r:s")
                    self.assertIn("401", str(wrong.exception))
                    with self.assertRaises(hubclient.HubError) as unknown:
                        await hubclient.HubAudioClient(http, url, "hub-token", "nobody").start("@alice:s", "!r:s")
                    self.assertIn("no such bot", str(unknown.exception))
                with self.assertRaises(hubclient.HubError):
                    async with aiohttp.ClientSession() as http:
                        await hubclient.HubAudioClient(http, "ws://127.0.0.1:1/call", "t", "jarvis").start("@alice:s", "!r:s")
        run(scenario())

    def test_start_times_out(self):
        async def scenario():
            import aiohttp
            hub = FakeHub(silent=True)
            async with TestServer(hub.app) as server:
                url = str(server.make_url("/call")).replace("http://", "ws://")
                async with aiohttp.ClientSession() as http:
                    client = hubclient.HubAudioClient(http, url, "hub-token", "jarvis", start_timeout=0.3)
                    started = asyncio.get_running_loop().time()
                    with self.assertRaises(hubclient.HubError) as late:
                        await client.start("@alice:s", "!r:s")
                    self.assertIn("did not take the call", str(late.exception))
                    self.assertLess(asyncio.get_running_loop().time() - started, 5)
                    self.assertEqual(await client.receive(), ("closed", {}))
        run(scenario())


class HubBridgeTest(unittest.TestCase):
    def test_the_session_is_chosen_by_the_configuration(self):
        async def scenario():
            import aiohttp
            from lk_bridge import hubcall
            made = []

            class RecordingHubSession(FakeSession):
                def __init__(self, cfg, http, room_id, caller):
                    super().__init__(cfg, None, room_id)
                    self.caller = caller
                    made.append(self)

            original = hubcall.HubCallSession
            hubcall.HubCallSession = RecordingHubSession
            try:
                fake = FakeServer()
                async with TestServer(fake.app) as server:
                    async with aiohttp.ClientSession() as http:
                        cfg = make_config(str(server.make_url("")).rstrip("/"))
                        cfg.hub_url, cfg.hub_token, cfg.hub_bot = "ws://hub/call", "t", "jarvis"
                        bridge = Bridge(cfg, http)
                        await bridge._matrix.login("jarvis", "pw", "d")
                        join = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {
                            "slot_id": "m.call#room", "member": {"id": "x", "membership": "join"}, "application": {"type": "m.call"}}}
                        await bridge._on_event("!r:s", join)
                        for _ in range(50):
                            if "!r:s" in bridge._calls:
                                break
                            await asyncio.sleep(0.02)
                        self.assertIn("!r:s", bridge._calls)
                        self.assertEqual((len(made), made[0].caller, made[0].started_with), (1, "@a:s", "J"))
                        # the hub writes the chat transcript itself: the bridge sends the member event and nothing else
                        self.assertEqual([r[1] for r in fake.requests if r[0] == "send"], ["org.matrix.msc4143.rtc.member"])
                        leave = {"type": "org.matrix.msc4143.rtc.member", "sender": "@a:s", "content": {"slot_id": "m.call#room", "member": {"id": "x", "membership": "leave"}}}
                        await bridge._on_event("!r:s", leave)
                        self.assertTrue(made[0].closed)
                        # without a hub the standalone call is made
                        cfg.hub_url = ""
                        from lk_bridge.call import CallSession
                        session = Bridge(cfg, http).make_session("!r:s", "@a:s", None)
                        self.assertIsInstance(session, CallSession)
            finally:
                hubcall.HubCallSession = original
        run(scenario())


if __name__ == "__main__":
    unittest.main()
