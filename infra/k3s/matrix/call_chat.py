#!/usr/bin/env python3
"""Makes sure a person has an unencrypted chat of two with a bot, the room a voice call to the bot is made in
(a call needs exactly two members). Does nothing when such a chat exists.

usage: call_chat.py <homeserver url> <person user id> <bot user id> <room name>
environment: PERSON_TOKEN and BOT_TOKEN, access tokens of the two accounts
"""
import json
import os
import sys
import urllib.error
import urllib.parse
import urllib.request


def main():
    api, person, bot, name = sys.argv[1:5]
    person_token = os.environ["PERSON_TOKEN"]
    bot_token = os.environ["BOT_TOKEN"]

    def call(method, path, token, data=None):
        request = urllib.request.Request(
            api + "/_matrix/client/v3" + path,
            data=None if data is None else json.dumps(data).encode(),
            headers={"Authorization": "Bearer " + token, "Content-Type": "application/json"},
            method=method)
        with urllib.request.urlopen(request, timeout=30) as response:
            return json.load(response)

    quote = lambda text: urllib.parse.quote(text, safe="")
    direct_path = "/user/%s/account_data/m.direct" % quote(person)
    try:
        direct = call("GET", direct_path, person_token)
    except urllib.error.HTTPError as error:
        if error.code != 404:
            raise
        direct = {}

    for room in direct.get(bot, []):
        try:
            members = call("GET", "/rooms/%s/joined_members" % quote(room), person_token)["joined"]
        except urllib.error.HTTPError as error:
            if error.code not in (403, 404):
                raise
            continue
        if set(members) == {person, bot}:
            print("Chat '%s' of %s: exists." % (name, person))
            return

    room = call("POST", "/createRoom", person_token,
                {"preset": "trusted_private_chat", "is_direct": True, "invite": [bot], "name": name})["room_id"]
    call("POST", "/rooms/%s/join" % quote(room), bot_token, {})
    direct.setdefault(bot, []).append(room)
    call("PUT", direct_path, person_token, direct)
    print("Chat '%s' of %s: created." % (name, person))


if __name__ == "__main__":
    try:
        main()
    except urllib.error.HTTPError as error:
        sys.exit("the server answered %d: %s" % (error.code, error.read().decode(errors="replace")[:300]))
    except urllib.error.URLError as error:
        sys.exit("the server cannot be reached: %s" % error.reason)
