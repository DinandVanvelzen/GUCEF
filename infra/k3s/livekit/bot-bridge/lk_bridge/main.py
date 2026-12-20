"""The bridge: watches the rooms of the bot for Element Call calls of people and joins them."""

import argparse
import asyncio
import logging
import signal
import time
from typing import Dict, Optional, Set, Tuple

import aiohttp

from . import config as config_module
from . import rtc_events, speech
from .matrix import MatrixClient, MatrixError

LOG = logging.getLogger("lk_bridge")


class ActiveCall:
    def __init__(self, session, room_id: str, caller: str, slot_id: str, member_id: str, legacy: bool):
        self.session = session
        self.room_id = room_id
        self.caller = caller
        self.slot_id = slot_id
        self.member_id = member_id
        self.legacy = legacy
        self.refresher: Optional[asyncio.Task] = None


class Bridge:
    def __init__(self, config, http: aiohttp.ClientSession, session_factory=None):
        self._config = config
        self._http = http
        self._matrix = MatrixClient(http, config.homeserver_url)
        self._speech = speech.Speech(http, config)
        self._calls: Dict[str, ActiveCall] = {}
        # the calls being joined: room id -> (the caller, the task that joins)
        self._joining: Dict[str, Tuple[str, asyncio.Task]] = {}
        # the background tasks: a reference is kept until they end, their failures are logged
        self._tasks: Set[asyncio.Task] = set()
        self._session_factory = session_factory

    def _spawn(self, coro, what: str) -> asyncio.Task:
        task = asyncio.create_task(coro)
        self._tasks.add(task)

        def done(finished: asyncio.Task) -> None:
            self._tasks.discard(finished)
            if not finished.cancelled() and finished.exception() is not None:
                LOG.error("%s failed", what, exc_info=finished.exception())

        task.add_done_callback(done)
        return task

    def allowed(self, sender: str) -> bool:
        if not self._config.users:
            return sender.endswith(":" + self._config.server_name)
        return sender in {f"@{name}:{self._config.server_name}" for name in self._config.users}

    async def run(self) -> None:
        await self._matrix.login(self._config.user, self._config.password, "livekit bridge")
        LOG.info("logged in as %s", self._matrix.user_id)
        try:
            async for response in self._matrix.sync():
                for room_id, room in response.get("rooms", {}).get("join", {}).items():
                    events = list(room.get("timeline", {}).get("events", [])) + rtc_events.sticky_events_of(room)
                    for event in events:
                        await self._on_event(room_id, event)
        finally:
            joins = [task for _, task in self._joining.values()]
            for task in joins:
                task.cancel()
            await asyncio.gather(*joins, return_exceptions=True)
            for room_id in list(self._calls):
                await self._end_call(room_id, "the bridge stops")
            await self._matrix.logout()

    async def _on_event(self, room_id: str, event: dict) -> None:
        member = rtc_events.parse_member_event(event, int(time.time() * 1000))
        if member is None or member.sender == self._matrix.user_id:
            return
        active = self._calls.get(room_id)
        joining = self._joining.get(room_id)
        if member.joined:
            # a join that was told to stop does not count
            if active is None and (joining is None or joining[1].cancelling()) and self.allowed(member.sender):
                task = self._spawn(self._join(room_id, member), f"joining the call in {room_id}")
                # also for a join cancelled before its first step, which runs none of its own code
                task.add_done_callback(lambda done: self._forget_join(room_id, done))
                self._joining[room_id] = (member.sender, task)
        elif joining is not None and joining[0] == member.sender and not joining[1].cancelling():
            # the caller left before the bot was in: the join stops and undoes what it did
            joining[1].cancel()
        elif active is not None and active.caller == member.sender:
            await self._end_call(room_id, "the caller left")

    def make_session(self, room_id: str, caller: str, show_turn):
        """The call to join: one the chat hub talks for when the audio socket of the hub is configured (the hub writes the chat
        transcript itself), otherwise the standalone pipeline of the bridge."""
        if self._session_factory:
            return self._session_factory(self._config, self._speech, room_id, show_turn)
        if self._config.hub_url:
            from .hubcall import HubCallSession
            return HubCallSession(self._config, self._http, room_id, caller)
        from .call import CallSession
        return CallSession(self._config, self._speech, room_id, show_turn)

    async def _join(self, room_id: str, caller: rtc_events.Member) -> None:
        session = None
        active: Optional[ActiveCall] = None
        try:
            # only a chat of two is answered: a group call is not for the bot
            members = await self._matrix.joined_members(room_id)
            if len(members) != 2 or self._matrix.user_id not in members:
                LOG.info("call in %s ignored: the room has %d members", room_id, len(members))
                return
            member_id = rtc_events.new_member_id()
            if caller.legacy:
                token = await self._matrix.legacy_token(self._config.jwt_public_url, room_id)
            else:
                token = await self._matrix.get_token(self._config.server_name, self._config.sfu_public_url,
                                                     room_id, caller.slot_id, member_id)
            async def show_turn(heard: str, answer: str) -> None:
                await self._matrix.send_text(room_id, f"I heard: {heard}")
                await self._matrix.send_text(room_id, answer)

            session = self.make_session(room_id, caller.sender, show_turn)
            await session.start(token)
            active = ActiveCall(session, room_id, caller.sender, caller.slot_id, member_id, caller.legacy)
            await self._announce(active)
            # from here on the call is known: no await until the join is done, so a leave event finds it in _calls
            active.refresher = self._spawn(self._refresh(active), f"renewing the call member event of {room_id}")
            self._calls[room_id] = active
            self._spawn(self._watch(active), f"watching the call in {room_id}")
        except asyncio.CancelledError:
            LOG.info("the join of the call in %s stopped: the caller left or the bridge stops", room_id)
            await self._undo_join(room_id, session, active)
        except Exception:
            LOG.exception("joining the call in %s failed", room_id)
            await self._undo_join(room_id, session, active)
        finally:
            self._forget_join(room_id, asyncio.current_task())

    def _forget_join(self, room_id: str, task: asyncio.Task) -> None:
        """Takes the room out of the joining state, unless a later join of it has taken over."""
        joining = self._joining.get(room_id)
        if joining is not None and joining[1] is task:
            del self._joining[room_id]

    async def _undo_join(self, room_id: str, session, active: Optional[ActiveCall]) -> None:
        """A join that did not finish (the call is not in _calls yet): the member event, when it may have been sent, is
        withdrawn and the session closed, which leaves the LiveKit room."""
        if active is not None:
            await self._send_leave(active)
        if session is not None:
            try:
                await session.close()
            except Exception:
                LOG.warning("the session of %s did not close cleanly", room_id, exc_info=True)

    async def _announce(self, active: ActiveCall) -> None:
        if active.legacy:
            await self._matrix.send_state(
                active.room_id, rtc_events.LEGACY_MEMBER_TYPE,
                rtc_events.legacy_state_key(self._matrix.user_id, self._matrix.device_id),
                rtc_events.build_legacy_content(active.room_id, self._matrix.device_id, self._config.jwt_public_url))
        else:
            await self._matrix.send_event(
                active.room_id, rtc_events.NEW_MEMBER_TYPES[0],
                rtc_events.build_member_content(active.slot_id, active.member_id, self._config.sfu_public_url,
                                                self._config.jwt_public_url),
                params={rtc_events.STICKY_PARAM: str(rtc_events.STICKY_DURATION_MS)})

    async def _refresh(self, active: ActiveCall) -> None:
        while True:
            await asyncio.sleep(rtc_events.STICKY_REFRESH_SECS)
            try:
                await self._announce(active)
            except (MatrixError, aiohttp.ClientError, asyncio.TimeoutError):
                LOG.warning("the call member event of %s could not be renewed", active.room_id)

    async def _watch(self, active: ActiveCall) -> None:
        await active.session.over.wait()
        if self._calls.get(active.room_id) is active:
            await self._end_call(active.room_id, "the LiveKit connection ended")

    async def _end_call(self, room_id: str, why: str) -> None:
        active = self._calls.pop(room_id, None)
        if active is None:
            return
        LOG.info("leaving the call in %s: %s", room_id, why)
        if active.refresher:
            active.refresher.cancel()
        await self._send_leave(active)
        await active.session.close()

    async def _send_leave(self, active: ActiveCall) -> None:
        try:
            if active.legacy:
                await self._matrix.send_state(active.room_id, rtc_events.LEGACY_MEMBER_TYPE,
                                              rtc_events.legacy_state_key(self._matrix.user_id, self._matrix.device_id), {})
            else:
                await self._matrix.send_event(active.room_id, rtc_events.NEW_MEMBER_TYPES[0],
                                              rtc_events.build_leave_content(active.slot_id, active.member_id),
                                              params={rtc_events.STICKY_PARAM: str(rtc_events.STICKY_DURATION_MS)})
        except (MatrixError, aiohttp.ClientError, asyncio.TimeoutError):
            LOG.warning("the leave event of %s could not be sent", active.room_id)


async def amain(path: str) -> None:
    cfg = config_module.load(path)
    async with aiohttp.ClientSession() as http:
        bridge = Bridge(cfg, http)
        task = asyncio.create_task(bridge.run())
        loop = asyncio.get_running_loop()
        for sig in (signal.SIGINT, signal.SIGTERM):
            loop.add_signal_handler(sig, task.cancel)
        try:
            await task
        except asyncio.CancelledError:
            pass


def main() -> None:
    parser = argparse.ArgumentParser(description="MatrixRTC (Element Call) call bridge")
    parser.add_argument("--config", required=True)
    parser.add_argument("--log-level", default="INFO")
    args = parser.parse_args()
    logging.basicConfig(level=args.log_level.upper(), format="%(asctime)s %(levelname)s %(name)s: %(message)s")
    asyncio.run(amain(args.config))


if __name__ == "__main__":
    main()
