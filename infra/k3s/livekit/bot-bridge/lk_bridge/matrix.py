"""A small Matrix client: password login, /sync, sending events, and the token request of MatrixRTC."""

import asyncio
import logging
import urllib.parse
import uuid
from typing import AsyncIterator, Optional

import aiohttp

LOG = logging.getLogger("lk_bridge.matrix")
TOKEN_PATHS = ("/_matrix/client/v1/rtc/livekit/get_token", "/_matrix/client/unstable/io.element.msc4195/rtc/livekit/get_token")


def quote(value: str) -> str:
    return urllib.parse.quote(value, safe="")


class MatrixError(Exception):
    def __init__(self, status: int, body):
        super().__init__(f"HTTP {status}: {body}")
        self.status = status
        self.body = body


class MatrixClient:
    def __init__(self, session: aiohttp.ClientSession, homeserver_url: str):
        self._session = session
        self._base = homeserver_url
        self.user_id = ""
        self.device_id = ""
        self._token = ""

    async def _request(self, method: str, path: str, json=None, params=None, timeout: int = 30):
        headers = {"Authorization": f"Bearer {self._token}"} if self._token else {}
        async with self._session.request(method, self._base + path, json=json, params=params, headers=headers,
                                         timeout=aiohttp.ClientTimeout(total=timeout)) as response:
            body = await response.json(content_type=None)
            if response.status >= 400:
                raise MatrixError(response.status, body)
            return body

    async def login(self, user: str, password: str, device_name: str) -> None:
        body = await self._request("POST", "/_matrix/client/v3/login", json={
            "type": "m.login.password", "identifier": {"type": "m.id.user", "user": user}, "password": password,
            "initial_device_display_name": device_name})
        self._token, self.user_id, self.device_id = body["access_token"], body["user_id"], body["device_id"]

    async def logout(self) -> None:
        try:
            await self._request("POST", "/_matrix/client/v3/logout", json={}, timeout=10)
        except (MatrixError, aiohttp.ClientError, asyncio.TimeoutError):
            pass

    async def joined_members(self, room_id: str) -> list:
        body = await self._request("GET", f"/_matrix/client/v3/rooms/{quote(room_id)}/joined_members")
        return list(body.get("joined", {}).keys())

    async def send_event(self, room_id: str, event_type: str, content: dict, params: Optional[dict] = None) -> str:
        path = f"/_matrix/client/v3/rooms/{quote(room_id)}/send/{quote(event_type)}/{uuid.uuid4().hex}"
        return (await self._request("PUT", path, json=content, params=params))["event_id"]

    async def send_state(self, room_id: str, event_type: str, state_key: str, content: dict) -> str:
        path = f"/_matrix/client/v3/rooms/{quote(room_id)}/state/{quote(event_type)}/{quote(state_key)}"
        return (await self._request("PUT", path, json=content))["event_id"]

    async def send_text(self, room_id: str, text: str) -> None:
        await self.send_event(room_id, "m.room.message", {"msgtype": "m.text", "body": text})

    async def get_token(self, server_name: str, sfu_url: str, room_id: str, slot_id: str, member_id: str) -> str:
        """The LiveKit token for the call member, from the Matrix server (which has lk-jwt-service answer)."""
        payload = {"server_name": server_name, "url": sfu_url, "room_id": room_id, "slot_id": slot_id, "member_id": member_id}
        last: Optional[MatrixError] = None
        for path in TOKEN_PATHS:
            try:
                return (await self._request("POST", path, json=payload))["jwt"]
            except MatrixError as error:
                if error.status not in (404, 405):
                    raise
                last = error
        raise last  # type: ignore[misc]

    async def legacy_token(self, jwt_service_url: str, room_id: str) -> str:
        """The token of the older /sfu/get endpoint of lk-jwt-service, with an OpenID token of the bot."""
        openid = await self._request("POST", f"/_matrix/client/v3/user/{quote(self.user_id)}/openid/request_token", json={})
        payload = {"room": room_id, "openid_token": openid, "device_id": self.device_id}
        async with self._session.post(f"{jwt_service_url}/sfu/get", json=payload, timeout=aiohttp.ClientTimeout(total=30)) as response:
            body = await response.json(content_type=None)
            if response.status >= 400:
                raise MatrixError(response.status, body)
        return body["jwt"]

    async def sync(self, timeout_ms: int = 30000) -> AsyncIterator[dict]:
        """Yields the /sync responses, the first one without a wait. An invitation is accepted."""
        since: Optional[str] = None
        while True:
            params = {"timeout": "0" if since is None else str(timeout_ms)}
            if since:
                params["since"] = since
            try:
                body = await self._request("GET", "/_matrix/client/v3/sync", params=params, timeout=timeout_ms // 1000 + 30)
            except (aiohttp.ClientError, asyncio.TimeoutError, MatrixError) as error:
                if isinstance(error, MatrixError) and error.status in (401, 403):
                    raise
                LOG.warning("sync failed: %s", error)
                await asyncio.sleep(5)
                continue
            first = since is None
            since = body["next_batch"]
            body["_initial"] = first
            yield body
