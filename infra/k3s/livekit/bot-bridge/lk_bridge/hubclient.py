"""The audio socket of the chat hub (protocol "gucef-callaudio.1", see tools/gucefChatHub/include/gucefChatHub_CAudioCallServer.h).

The hub does the conversation (speech to text, the model with its tools and memory, speech, interruption); this client only
moves audio: 16 kHz mono signed 16 bit little endian PCM in both directions as binary messages, and a few JSON messages.
"""

import asyncio
import json
import logging
from typing import Optional

import aiohttp

LOG = logging.getLogger("lk_bridge.hubclient")
SUB_PROTOCOL = "gucef-callaudio.1"
SAMPLE_RATE = 16000
START_TIMEOUT_SECS = 10.0


class HubError(Exception):
    """The hub refused the call or the socket failed; the message says why."""


class HubAudioClient:
    def __init__(self, http: aiohttp.ClientSession, url: str, token: str, bot: str, start_timeout: float = START_TIMEOUT_SECS):
        """start_timeout: the seconds start() waits for the hub to take the call"""
        self._http = http
        self._start_timeout = start_timeout
        self._url = url
        self._token = token
        self._bot = bot
        self._ws: Optional[aiohttp.ClientWebSocketResponse] = None
        self.call_id = ""
        self.speaking = False

    async def start(self, user: str, room: str, call: str = "") -> None:
        """Opens the socket and starts the call for `user` (a Matrix id) in `room`; raises HubError when the hub says no or
        does not take the call within the start timeout (connecting included)."""
        try:
            await asyncio.wait_for(self._start(user, room, call), self._start_timeout)
        except asyncio.TimeoutError as error:
            await self.close()
            raise HubError(f"the hub did not take the call within {self._start_timeout:g} s") from error
        except HubError:
            raise
        except BaseException:  # cancellation or a socket failure: the socket does not stay open
            await self.close()
            raise

    async def _start(self, user: str, room: str, call: str) -> None:
        try:
            self._ws = await self._http.ws_connect(self._url, protocols=(SUB_PROTOCOL,), max_msg_size=1 << 20,
                                                   headers={"Authorization": f"Bearer {self._token}"}, heartbeat=30)
        except aiohttp.WSServerHandshakeError as error:
            raise HubError(f"the hub refused the connection (status {error.status})") from error
        except (aiohttp.ClientError, OSError) as error:
            raise HubError(f"the hub cannot be reached: {error}") from error
        message = {"type": "start", "bot": self._bot, "user": user, "room": room, "sampleRate": SAMPLE_RATE}
        if call:
            message["call"] = call
        await self._ws.send_str(json.dumps(message))
        while True:
            kind, payload = await self.receive()
            if kind == "started":
                self.call_id = str(payload.get("call", ""))
                return
            if kind in ("error", "closed", "ended"):
                await self.close()
                raise HubError(f"the hub did not start the call: {payload.get('message') or payload.get('code') or kind}")

    async def send_audio(self, pcm: bytes) -> None:
        if self._ws is not None and not self._ws.closed and pcm:
            await self._ws.send_bytes(pcm)

    async def interrupt(self) -> None:
        """The person talks over the bot, or wants it to stop: the hub cuts the answer off."""
        await self._send({"type": "interrupt"})

    async def receive(self):
        """The next thing from the hub: ("audio", bytes), (type, message) for a JSON message ("started", "speaking", "ended",
        "error", ...) or ("closed", {}) when the socket ended."""
        if self._ws is None:
            return "closed", {}
        message = await self._ws.receive()
        if message.type == aiohttp.WSMsgType.BINARY:
            return "audio", message.data
        if message.type == aiohttp.WSMsgType.TEXT:
            try:
                body = json.loads(message.data)
            except ValueError:
                return "error", {"code": "bad_json", "message": "the hub sent something that is not JSON"}
            kind = str(body.get("type", ""))
            if kind == "speaking":
                self.speaking = bool(body.get("active"))
            return kind, body
        return "closed", {}

    async def _send(self, body: dict) -> None:
        if self._ws is not None and not self._ws.closed:
            await self._ws.send_str(json.dumps(body))

    async def close(self) -> None:
        """Ends the call (the hub closes the conversation) and the socket."""
        if self._ws is None:
            return
        ws, self._ws = self._ws, None
        if not ws.closed:
            try:
                await ws.send_str(json.dumps({"type": "end"}))
            except (aiohttp.ClientError, ConnectionError):
                pass
        await ws.close()
