"""The configuration of the bridge: a JSON file made by ../setup.sh, plus secrets from the environment."""

import json
import os
from dataclasses import dataclass, field
from typing import List


@dataclass
class Config:
    homeserver_url: str
    server_name: str
    user: str
    password: str
    sfu_public_url: str          # the url clients know the SFU by; the token request names it
    jwt_public_url: str          # the url of lk-jwt-service, for the call member event and /sfu/get
    sfu_internal_url: str        # where the bridge connects to the SFU
    stt_url: str
    stt_model: str
    stt_language: str
    tts_url: str
    tts_model: str
    tts_voice: str
    tts_english: str
    llm_url: str
    llm_model: str
    llm_api_key: str
    llm_max_tokens: int
    system_prompt: str
    bot_name: str
    users: List[str] = field(default_factory=list)
    vad_level: float = 0.015
    vad_silence_ms: int = 700
    hub_url: str = ""            # the audio socket of the chat hub; empty: the bridge does the conversation itself
    hub_token: str = ""
    hub_bot: str = ""
    hub_start_timeout: float = 10.0   # the seconds the bridge waits for the hub to take a call


def load(path: str, environ=None) -> Config:
    environ = os.environ if environ is None else environ
    with open(path, encoding="utf-8") as handle:
        raw = json.load(handle)
    hub = raw.get("hub") or {}
    matrix, livekit = raw["matrix"], raw["livekit"]
    # with a hub the bridge only moves audio: the speech services and the model are the hub's
    stt, tts, llm = (raw.get("stt") or {}, raw.get("tts") or {}, raw.get("llm") or {}) if hub.get("url") else (raw["stt"], raw["tts"], raw["llm"])
    hub_token = ""
    if hub.get("url"):
        hub_token = environ.get(hub.get("tokenEnv", ""), "")
        if not hub_token:
            raise ValueError(f"the environment variable {hub.get('tokenEnv')} holds no token for the audio socket of the hub")
    password = environ.get(matrix.get("passwordEnv", ""), "")
    if not password:
        raise ValueError(f"the environment variable {matrix.get('passwordEnv')} holds no password")
    key_env = llm.get("apiKeyEnv", "")
    return Config(
        homeserver_url=matrix["homeserverUrl"].rstrip("/"), server_name=matrix["serverName"], user=matrix["user"],
        password=password, sfu_public_url=livekit["publicUrl"], jwt_public_url=livekit["jwtUrl"],
        sfu_internal_url=livekit["internalUrl"], stt_url=stt.get("baseUrl", "").rstrip("/"), stt_model=stt.get("model", ""),
        stt_language=stt.get("language", ""), tts_url=tts.get("baseUrl", "").rstrip("/"), tts_model=tts.get("model", "zonos3"),
        tts_voice=tts.get("voice", ""), tts_english=tts.get("english", "en_gb"), llm_url=llm.get("baseUrl", "").rstrip("/"),
        llm_model=llm.get("model", ""), llm_api_key=environ.get(key_env, "") if key_env else "",
        llm_max_tokens=int(llm.get("maxTokens", 600)), system_prompt=llm.get("systemPrompt", ""),
        bot_name=raw.get("botName", matrix["user"]), users=list(raw.get("users", [])),
        vad_level=float(raw.get("vad", {}).get("level", 0.015)), vad_silence_ms=int(raw.get("vad", {}).get("silenceMs", 700)),
        hub_url=hub.get("url", ""), hub_token=hub_token, hub_bot=hub.get("bot", ""),
        hub_start_timeout=float(hub.get("startTimeoutSecs", 10)))
