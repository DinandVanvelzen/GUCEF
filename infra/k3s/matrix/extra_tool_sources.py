#!/usr/bin/env python3
"""
Turns MATRIX_EXTRA_TOOL_SOURCES into tool sources of the chat hub.

usage: extra_tool_sources.py OUTDIR KUBECTL...        (the JSON list is in the environment variable MATRIX_EXTRA_TOOL_SOURCES)

MATRIX_EXTRA_TOOL_SOURCES is a JSON list; each entry names a source and the Secret that describes it:
  { "name": "desk", "secret": "namespace/secret-name", "users": "alice", "rooms": false, "bots": "jarvis" }
The Secret holds the data keys
  token         the bearer token of the server
  source.json   the source: "url" and optionally "tools", "timeoutSecs", "maxResponseMiB", "untrusted", "allowPlainHttp",
                "needsVoice", "localModelOnly", "privateResults"
  ca.crt        optional: the authority the server is trusted by
The address and the token reach the hub as files of the Secret matrix-hub-tools, never as text of the configuration. The
accounts and rooms come from the entry (whoever sets up the hub decides who may use a source, not the server). A
source that allows changes is refused, and so is one with privateResults whose entry has "rooms": true.

Writes into OUTDIR: <name>.token, <name>.url, <name>.ca.crt (when there is one), sources.fragment (the hub entries, separated by commas) and
bots.txt (one line "name bot,bot" per source). Prints one line per source with its name and the flags, no address.
"""
import base64
import json
import os
import re
import subprocess
import sys

NAME = re.compile(r'^[a-z0-9][a-z0-9_-]{0,31}$')
ACCOUNTS = re.compile(r'^[a-z0-9._=:@/,*-]*$')
SECRET = re.compile(r'^([a-z0-9][a-z0-9.-]*)/([a-z0-9][a-z0-9.-]*)$')
RESERVED = {'ci', 'web', 'devices', 'images', 'assets'}
COPIED = ('tools', 'timeoutSecs', 'maxResponseMiB', 'untrusted', 'allowPlainHttp', 'needsVoice', 'localModelOnly', 'privateResults')
BOOLS = ('untrusted', 'allowPlainHttp', 'needsVoice', 'localModelOnly', 'privateResults')
HUB_DIR = '/etc/gucef-chat-hub-tools'


def fail(text):
    sys.stderr.write('ERROR: MATRIX_EXTRA_TOOL_SOURCES: %s\n' % text)
    sys.exit(1)


def write_private(path, data):
    fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    with os.fdopen(fd, 'wb') as f:
        f.write(data)


def main():
    out = sys.argv[1]
    kubectl = sys.argv[2:]
    text = os.environ.get('MATRIX_EXTRA_TOOL_SOURCES', '').strip()
    try:
        entries = json.loads(text) if text else []
    except ValueError as e:
        fail('not valid JSON (%s)' % e)
    if not isinstance(entries, list):
        fail('it must be a JSON list')
    sources = []
    bots = []
    seen = set()
    for entry in entries:
        if not isinstance(entry, dict):
            fail('every entry must be an object')
        name = entry.get('name', '')
        if not isinstance(name, str) or not NAME.match(name) or name in RESERVED or name in seen:
            fail('the name "%s" is not usable: lower case letters, digits, - and _, not one of %s, and once' % (name, ', '.join(sorted(RESERVED))))
        seen.add(name)
        secret = SECRET.match(entry.get('secret', '') if isinstance(entry.get('secret', ''), str) else '')
        if not secret:
            fail('source %s: "secret" must be namespace/name' % name)
        users = entry.get('users', '')
        if isinstance(users, list):
            users = ','.join(users)
        users = users.replace(' ', ',') if isinstance(users, str) else None
        if not users or not ACCOUNTS.match(users):
            fail('source %s: "users" must name accounts, separated by commas or spaces' % name)
        rooms = entry.get('rooms', False)
        if not isinstance(rooms, bool):
            fail('source %s: "rooms" must be true or false' % name)
        botlist = entry.get('bots', 'jarvis')
        if isinstance(botlist, list):
            botlist = ','.join(botlist)
        botlist = botlist.replace(' ', ',') if isinstance(botlist, str) else ''
        if not re.match(r'^[a-z0-9_,-]+$', botlist):
            fail('source %s: "bots" must name bots, separated by commas' % name)

        result = subprocess.run(kubectl + ['-n', secret.group(1), 'get', 'secret', secret.group(2), '-o', 'json'],
                                stdout=subprocess.PIPE, stderr=subprocess.PIPE)
        if result.returncode != 0:
            fail('source %s: the Secret %s cannot be read' % (name, entry['secret']))
        data = json.loads(result.stdout).get('data', {})
        for key in ('token', 'source.json'):
            if key not in data:
                fail('source %s: the Secret %s has no "%s"' % (name, entry['secret'], key))
        try:
            description = json.loads(base64.b64decode(data['source.json']))
        except ValueError:
            fail('source %s: "source.json" of the Secret is not valid JSON' % name)
        if not isinstance(description, dict) or not isinstance(description.get('url'), str) or not description['url']:
            fail('source %s: "source.json" has no "url"' % name)
        if description.get('allowChanges'):
            fail('source %s: a source from here cannot have allowChanges' % name)
        for key in BOOLS:
            if key in description and not isinstance(description[key], bool):
                fail('source %s: "%s" must be true or false' % (name, key))
        if rooms and description.get('privateResults'):
            fail('source %s: a source with privateResults cannot have "rooms": true, its answers would be posted where others read them' % name)

        write_private(os.path.join(out, name + '.token'), base64.b64decode(data['token']).strip())
        write_private(os.path.join(out, name + '.url'), description['url'].encode('utf-8') + b'\n')
        source = {'name': name, 'urlFile': '%s/%s.url' % (HUB_DIR, name), 'tokenFile': '%s/%s.token' % (HUB_DIR, name),
                  'tokenFileMode': 'mounted-secret', 'users': users, 'rooms': rooms}
        if 'ca.crt' in data:
            write_private(os.path.join(out, name + '.ca.crt'), base64.b64decode(data['ca.crt']))
            source['caFile'] = '%s/%s.ca.crt' % (HUB_DIR, name)
        for key in COPIED:
            if key in description:
                source[key] = description[key]
        sources.append(source)
        bots.append('%s %s' % (name, botlist))
        flags = [k for k in BOOLS if source.get(k)]
        print('  extra tool source %s for %s%s' % (name, users, (' (' + ', '.join(flags) + ')') if flags else ''))
    write_private(os.path.join(out, 'sources.fragment'), ', '.join(json.dumps(x) for x in sources).encode('utf-8'))
    write_private(os.path.join(out, 'bots.txt'), ('\n'.join(bots) + ('\n' if bots else '')).encode('utf-8'))


main()
