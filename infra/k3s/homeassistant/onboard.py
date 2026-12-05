"""First start of Home Assistant through its API. setup.sh runs this inside the Home Assistant container.

Reads one JSON object on stdin:
  port, username, password      the server on 127.0.0.1 and its owner account
  name, language, location_name, time_zone, country, currency, latitude, longitude
                                used for the onboarding only
  internal_url                  the address of the server on the local network, used for the onboarding only
  token_name                    the name of the long-lived access token
  token                         the token the client has now, may be empty

Does the onboarding steps that are open, and makes a new long-lived access token when the given one is not
accepted. Nothing is changed when the onboarding is done and the token works.

Prints one JSON object on stdout: {"onboarded": <steps done now>, "token": <new token, or null>}.
Exit status 2: the server does not accept the user name and password.
"""

import asyncio
import json
import sys

import aiohttp

TOKEN_LIFESPAN_DAYS = 3650
STEPS = ("user", "core_config", "analytics", "integration")


class BadLogin(Exception):
    pass


def log(message):
    print(message, file=sys.stderr, flush=True)


async def checked(response):
    if response.status >= 300:
        raise RuntimeError(f"{response.method} {response.url.path}: HTTP {response.status}: {await response.text()}")
    return await response.json(content_type=None)


async def open_steps(session, base):
    """The onboarding steps not done yet. Waits for the server to answer."""
    error = None
    for _ in range(150):
        try:
            async with session.get(f"{base}/api/onboarding") as response:
                # the view is gone once the server started with the onboarding done
                if response.status == 404:
                    async with session.get(f"{base}/manifest.json") as alive:
                        if alive.status == 200:
                            return []
                elif response.status == 200:
                    return [s["step"] for s in await response.json() if not s["done"]]
                error = f"HTTP {response.status}"
        except aiohttp.ClientError as exception:
            error = exception
        await asyncio.sleep(2)
    raise RuntimeError(f"Home Assistant does not answer on {base}: {error}")


async def tokens_for_code(session, base, client_id, code):
    form = {"grant_type": "authorization_code", "code": code, "client_id": client_id}
    async with session.post(f"{base}/auth/token", data=form) as response:
        return await checked(response)


async def log_in(session, base, client_id, username, password):
    start = {"client_id": client_id, "handler": ["homeassistant", None], "redirect_uri": client_id}
    async with session.post(f"{base}/auth/login_flow", json=start) as response:
        flow = await checked(response)
    answer = {"client_id": client_id, "username": username, "password": password}
    async with session.post(f"{base}/auth/login_flow/{flow['flow_id']}", json=answer) as response:
        result = await checked(response)
    if result.get("type") != "create_entry":
        raise BadLogin(result.get("errors") or result.get("step_id") or result.get("type"))
    return await tokens_for_code(session, base, client_id, result["result"])


class Socket:
    """The WebSocket API, authenticated."""

    def __init__(self, session, base, access_token):
        self.session = session
        self.url = f"{base}/api/websocket"
        self.access_token = access_token
        self.number = 0

    async def __aenter__(self):
        self.ws = await self.session.ws_connect(self.url)
        await self.ws.receive_json()
        await self.ws.send_json({"type": "auth", "access_token": self.access_token})
        reply = await self.ws.receive_json()
        if reply["type"] != "auth_ok":
            raise RuntimeError(f"WebSocket authentication failed: {reply}")
        return self

    async def __aexit__(self, *_):
        await self.ws.close()

    async def call(self, kind, **fields):
        self.number += 1
        await self.ws.send_json({"id": self.number, "type": kind, **fields})
        while True:
            reply = await self.ws.receive_json()
            if reply.get("id") == self.number and reply["type"] == "result":
                if not reply["success"]:
                    raise RuntimeError(f"{kind}: {reply['error']}")
                return reply["result"]


def core_settings(request):
    settings = {
        "location_name": request["location_name"],
        "time_zone": request["time_zone"],
        "language": request["language"],
        "internal_url": request["internal_url"],
        "unit_system": "us_customary" if request["country"] in ("US", "LR", "MM") else "metric",
    }
    for key in ("country", "currency"):
        if request[key]:
            settings[key] = request[key]
    for key in ("latitude", "longitude"):
        if request[key]:
            settings[key] = float(request[key])
    return settings


async def token_works(session, base, token):
    async with session.get(f"{base}/api/", headers={"Authorization": f"Bearer {token}"}) as response:
        if response.status in (401, 403):
            return False
        await checked(response)
        return True


async def run(request):
    base = f"http://127.0.0.1:{request['port']}"
    client_id = f"{base}/"
    result = {"onboarded": [], "token": None}

    async with aiohttp.ClientSession(timeout=aiohttp.ClientTimeout(total=60)) as session:
        steps = await open_steps(session, base)
        if not steps and request["token"] and await token_works(session, base, request["token"]):
            return result

        if "user" in steps:
            log(f"Creating the owner account {request['username']}")
            account = {
                "client_id": client_id,
                "name": request["name"],
                "username": request["username"],
                "password": request["password"],
                "language": request["language"],
            }
            async with session.post(f"{base}/api/onboarding/users", json=account) as response:
                code = (await checked(response))["auth_code"]
            tokens = await tokens_for_code(session, base, client_id, code)
            result["onboarded"].append("user")
        else:
            tokens = await log_in(session, base, client_id, request["username"], request["password"])
        headers = {"Authorization": f"Bearer {tokens['access_token']}"}

        try:
            async with Socket(session, base, tokens["access_token"]) as socket:
                for step in STEPS[1:]:
                    if step not in steps:
                        continue
                    log(f"Onboarding: {step}")
                    body = None
                    if step == "core_config":
                        await socket.call("config/core/update", **core_settings(request))
                    elif step == "integration":
                        body = {"client_id": client_id, "redirect_uri": client_id}
                    async with session.post(f"{base}/api/onboarding/{step}", json=body, headers=headers) as response:
                        await checked(response)
                    result["onboarded"].append(step)

                if not (request["token"] and await token_works(session, base, request["token"])):
                    # token names are unique per user
                    for token in await socket.call("auth/refresh_tokens"):
                        if token["type"] == "long_lived_access_token" and token["client_name"] == request["token_name"]:
                            await socket.call("auth/delete_refresh_token", refresh_token_id=token["id"])
                    log(f"Making the access token {request['token_name']}")
                    result["token"] = await socket.call(
                        "auth/long_lived_access_token",
                        client_name=request["token_name"],
                        lifespan=TOKEN_LIFESPAN_DAYS,
                    )
        finally:
            form = {"token": tokens["refresh_token"], "action": "revoke"}
            async with session.post(f"{base}/auth/token", data=form):
                pass

    if result["token"]:
        async with aiohttp.ClientSession() as session:
            if not await token_works(session, base, result["token"]):
                raise RuntimeError("The new access token is not accepted.")
    return result


def main():
    request = json.load(sys.stdin)
    try:
        print(json.dumps(asyncio.run(run(request))))
    except BadLogin as error:
        log(f"The login of {request['username']} is not accepted: {error}")
        sys.exit(2)


if __name__ == "__main__":
    main()
