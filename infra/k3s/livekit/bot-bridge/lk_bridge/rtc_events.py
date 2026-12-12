"""MatrixRTC membership events: what a call member looks like, and what this bridge sends to join a call.

Two shapes exist. The current one (MSC4143 with MSC4195 tokens) is the sticky event m.rtc.member, sent as
org.matrix.msc4143.rtc.member by the clients that predate the final identifiers. The older one is the state event
org.matrix.msc3401.call.member that Element Call used before; its token comes from the /sfu/get endpoint of
lk-jwt-service. Both are read; the bridge answers in the shape the caller used.
"""

import secrets
from dataclasses import dataclass
from typing import Optional

NEW_MEMBER_TYPES = ("org.matrix.msc4143.rtc.member", "m.rtc.member")
LEGACY_MEMBER_TYPE = "org.matrix.msc3401.call.member"
DEFAULT_SLOT_ID = "m.call#room"
STICKY_PARAM = "org.matrix.msc4354.sticky_duration_ms"
# the member event is sent again before it stops being sticky; a bridge that dies leaves its member for at most this long
STICKY_DURATION_MS = 600_000
STICKY_REFRESH_SECS = 240


@dataclass
class Member:
    sender: str
    event_type: str
    joined: bool
    legacy: bool
    slot_id: str
    member_id: str
    device_id: str


def _legacy_expired(content: dict, origin_ts: Optional[int], now_ms: Optional[int]) -> bool:
    expires = content.get("expires")
    if origin_ts is None or now_ms is None or not isinstance(expires, int):
        return False
    return origin_ts + expires < now_ms


def parse_member_event(event: dict, now_ms: Optional[int] = None) -> Optional[Member]:
    """The call member an event describes, or None when it is not a call member event."""
    event_type = event.get("type", "")
    sender = event.get("sender", "")
    content = event.get("content")
    if not sender or not isinstance(content, dict):
        return None
    if event_type in NEW_MEMBER_TYPES:
        member = content.get("member") if isinstance(content.get("member"), dict) else {}
        member_id = str(member.get("id") or content.get("sticky_key") or content.get("msc4354_sticky_key") or "")
        joined = member.get("membership") == "join" and "application" in content
        return Member(sender, event_type, joined, False, str(content.get("slot_id") or DEFAULT_SLOT_ID),
                      member_id, str(content.get("device_id") or ""))
    if event_type == LEGACY_MEMBER_TYPE:
        # a leave is an empty content; a join names the application
        joined = content.get("application") == "m.call" and not _legacy_expired(content, event.get("origin_server_ts"), now_ms)
        return Member(sender, event_type, joined, True, DEFAULT_SLOT_ID, "", str(content.get("device_id") or ""))
    return None


def new_member_id() -> str:
    """A fresh identifier for one join of one slot: MSC4143 wants a cryptographically random one."""
    return secrets.token_urlsafe(16)


def build_member_content(slot_id: str, member_id: str, sfu_url: str, jwt_service_url: str) -> dict:
    """Content of the m.rtc.member event with which the bridge joins a slot."""
    return {
        "slot_id": slot_id,
        "member": {"id": member_id, "membership": "join"},
        "application": {"type": slot_id.split("#", 1)[0]},
        "transports": {
            "published": [{"type": "livekit", "url": sfu_url, "livekit_service_url": jwt_service_url}],
            "can_subscribe": ["livekit"],
        },
        "sticky_key": member_id,
        "msc4354_sticky_key": member_id,
    }


def build_leave_content(slot_id: str, member_id: str) -> dict:
    return {
        "slot_id": slot_id,
        "member": {"id": member_id, "membership": "leave"},
        "leave_reason": {"code": "leave"},
        "sticky_key": member_id,
        "msc4354_sticky_key": member_id,
    }


def legacy_state_key(user_id: str, device_id: str) -> str:
    return f"_{user_id}_{device_id}_m.call"


def build_legacy_content(room_id: str, device_id: str, jwt_service_url: str) -> dict:
    return {
        "application": "m.call",
        "call_id": "",
        "scope": "m.room",
        "device_id": device_id,
        "expires": 14_400_000,
        "focus_active": {"type": "livekit", "focus_selection": "oldest_membership"},
        "foci_preferred": [{"type": "livekit", "livekit_alias": room_id, "livekit_service_url": jwt_service_url}],
        "m.call.intent": "audio",
    }


def sticky_events_of(room_sync: dict) -> list:
    """The sticky events of the /sync data of a room that the timeline does not hold already."""
    for key in ("msc4354_sticky", "sticky"):
        section = room_sync.get(key)
        if isinstance(section, dict) and isinstance(section.get("events"), list):
            return section["events"]
    return []
