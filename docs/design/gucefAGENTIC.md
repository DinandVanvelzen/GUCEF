# gucefAGENTIC: agents that use language models and tools

`platform/gucefAGENTIC` is the shared home of agent wiring, so that a chat bot, an MCP gateway or any other application
does not grow its own copy. Its first user is `tools/gucefChatHub`, whose bots chat by text and voice.

## Principles

- Interfaces define the concepts; implementations are swappable, the agent loop included.
- A tool is reached where it runs, over MCP (`COM::CMcpClient`). A tool source is configuration: address, token, who may
  use it.
- An agent never has more rights than the person who asked, and neither does anything it delegates to.
- Models for speech, images and video stay in their own modules (an interface plus plugins, as `gucefSPEECH`).
  gucefAGENTIC may depend on them, never the other way round.

```
 gucefChatHub (bots, rooms, calls)        other applications
        \                                   /
                   gucefAGENTIC
          /             |              \
   gucefSPEECH     gucefCOM (MCP) ------> MCP servers: CI, web, devices, images, ...
```

## What the module has

| Concept | Class | Meaning |
|---|---|---|
| Brain | `CIChatModel` | one model call with tools, streamed or whole; one implementation per vendor |
| Agent | `CIAgent` | takes a request, runs it to an answer |
| Loop | `CToolLoopAgent` | calls the model, runs the tools it asks for, until it answers |
| Run | `CAgentRun` | one running request: cancel, and its budget of model calls, tool calls, tokens and time |
| Events | `CIAgentEventSink` | streamed text, tool started and done |
| Tools | `CIAgentToolProvider` | lists and calls tools |
| Tools of an MCP server | `CMcpToolProvider` | offers the tools a server declares read only, unless told to allow changes |
| Agent as tool | `CAgentTool` | an agent with its own tools, offered as one tool that takes a question; the pictures of its run come back with its answer |
| Voice | `CAgentSpokenResponder` | an agent as the answering side of a spoken conversation; says "one moment" while a tool runs |
| Sessions | `CIAgentSessionStore` | the text of a conversation per session key; `CFileAgentSessionStore` keeps it in files |
| Attachments | `CAgentAttachment` | a file a tool made for the person (a picture), carried next to the answer in `CAgentResult::attachments` |
| Background tasks | `CDelegatedTasks` | jobs handed to agents of another server (`run_agent_task`), followed in the background, reported once |
| Task tools | `CDelegatedTaskTools` | `task_start`, `task_status` and `task_cancel` for the request of one person |

### The loop

A request is a system prompt, the messages so far and the tool providers the person may use. The loop lists the tools,
calls the model and, as long as the model asks for tools, calls them and hands back the results. A tool that is not on the
list, or a call that fails, becomes an error result the model can react to. A provider that cannot be reached is left out.

An assistant message keeps what the vendor attached to it (such as signed thinking blocks) so that it can be sent back
unchanged within the run.

### Specialists

One model handles a few dozen tools well, not hundreds, so a domain can have an agent of its own that the main agent asks
as one tool (`CAgentTool`). The specialist starts with its instructions and the question, nothing else of the
conversation, and can use its own tools only. What its run costs in tokens counts for the request that asked.

The web specialist (`web_lookup`) searches and reads pages with the tools of `tools/gucefMcpWeb`.

The device tools of `tools/gucefMcpDevices` (`devices_list`, `device_get`, `device_command`) go to the bot itself,
not to a specialist: they are three tools, and a specialist would add a model call to every spoken command.
The devices come from a Home Assistant, from WiiM streamers controlled directly over their local API
(`--wiim-hosts`) and from a Russound multi-zone controller (`--russound-host`, `--russound-port`): its zones are
devices `russound:c<controller>z<zone>` with power, volume and source, reached over RNET through a serial-to-TCP
bridge of its RS-232 control port (see `plugins/DEVICECONTROL/devicecontrolpluginRUSSOUND/README.md`). The settings of
the cluster install are in `infra/k3s/devicecontrol/config.env.example`.

### Pictures

`tools/gucefMcpImage` offers `image_generate`: it asks sd-server of stable-diffusion.cpp for a picture and returns it as
an MCP image block. `CMcpToolProvider::CallToolWithAttachments` takes such blocks out of the result: the model gets a
line of text ("the picture is made and shown to the person"), never the bytes, and the loop gathers the pictures in
`CAgentResult::attachments`. gucefChatHub posts them in the room or private chat of the request, after the answer; for a
call in the private chat with the caller. `IChatBackend::SendImage` does the posting; the Matrix backend uploads the
file to the media repository of the server and sends an `m.image` event. It cannot post in rooms with end-to-end
encryption, where it does not read either.

`image_generate` is read only: it changes nothing outside the conversation, so it needs no `allowChanges`, and
`CanChangeThings` stays false. The rule of content from outside (below) applies to it as to other tools: after a web
lookup it is refused for the rest of that request, so a page cannot make the bot post pictures. Pictures from a
provider that returns content from outside are dropped, unless the provider says its pictures may be shown (the asset
store, below). The prompt is not written to the logs, nor into the picture
file.

The picture interface (`CIImageGenerator`) lives in `gucefMcpImage`; a platform module with an interface and plugins,
as `gucefSPEECH`, is its place once a second user or engine needs it.

### The asset store

A person asks about the assets of the owner: "which dragon models do I have?", "may I use the medieval pack in a
game?", "show me the sword". The bot asks the asset specialist (`asset_lookup`, `CAgentToolSettings::AssetLookup()`),
which alone has the tools `store_search`, `store_asset`, `store_pack` and `render_sheet` of `tools/AssetToolsMcp`.

Decisions:

- No new server. `AssetToolsMcp` already serves the asset tools of `gucefASSETSTORE` over MCP, and its remote mode is a
  paired device of the asset store service (`tools/AssetStoreService`), so it runs as a pod of its own
  (`infra/k3s/assettools`) with the Streamable HTTP transport and a bearer token, reached by the hub only.
- A specialist, not the tools themselves: the search tool has a large schema (facets of the vocabulary of the store),
  looking something up takes several calls (search, details, picture), and the bot of a voice call keeps a short tool
  list. A question about assets costs one model call more; device commands, which are spoken more often, do not.
- Read only, enforced where the tools are served: the exposure file of the asset tools opens no group of tools that
  change something (the "read" group is the only one that is always on), denies the read tools the bots do not need
  (the online stores with the sessions of the owner, jobs, the workbench session) and sets the tool profile "find".
  A hidden tool is refused when it is called by name. The hub then offers only tools the server declares read only
  (no `allowChanges`) and only the four it names. Without an exposure file the asset tools fall back to their closed
  defaults, the read tools only.
- The device is paired with the roles `owner,mcp`: the store serves only devices with the role `owner`, and the
  machine role `mcp` keeps it from signing in to online stores, from the keyring and from the run-time settings, and
  marks its renders as those of a machine caller. The licence gate of the store applies to every picture.
- The titles, descriptions and tags of packs are written by their sellers: content from outside. The source is always
  untrusted (`"specialist": "assets"`), cannot have `allowChanges`, and after an asset lookup the loop refuses the tools
  of other providers for the rest of the request; the answer is marked `fromOutside`. So asset metadata can neither
  switch a device nor start a task.
- Pictures: `render_sheet` makes a contact sheet of an asset or a pack, a new preview that changes nothing in the store
  (the headless workbench as the renderer of the store service). A provider says whether its pictures may be shown
  (`CIAgentToolProvider::MayShowAttachments()`, by default when its results are not from outside);
  `CMcpToolProvider::SetPicturesAreShown()` says so for the asset store, whose pictures are renders of the owner's
  own assets while its text stays untrusted. A specialist (`CAgentTool`) hands the pictures of its run up with its
  answer; its own loop has already left out those of tools that may not show theirs.
- Off by default (`MATRIX_ASSET_USERS` empty); private chats and calls unless `MATRIX_ASSET_ROOMS=true`.

Not implemented:

- Stored thumbnails: the store keeps pictures the workbenches rendered, but a remote client reads them as files of the
  share of the service, which `AssetToolsMcp` in its remote mode does not mount. Until then the only picture is a
  contact sheet, which needs a renderer at the store service.
- Other headless workbench operations (opening an asset in a session, captures of views): they keep a session of the
  workbench and belong to the profiles rig and anim, which also edit; a read-only subset needs its own profile.

### Content from outside

Anyone can write a web page, and a model may take what it reads for an instruction. A provider says whether its results
come from outside (`ReturnsUntrustedContent`). Once the loop has handed such a result to the model, it refuses the tools
of all other providers for the rest of that request. A specialist that reads untrusted content is itself untrusted to the
agent that asks it. The rule limits what injected text can set in motion; it does not make the text true, and the answer
stays in the history of the conversation.

An answer written after such content is marked in the history (`CChatMessage::fromOutside`, kept by the session store).
A provider says whether its tools can change things (`CanChangeThings`, such as `CMcpToolProvider` with changes
allowed). A request with such a provider does not show the model the text of marked answers: a note stands in their
place, and the questions stay. So a web page can neither switch a device in the request that read it nor in a later one.

`gucefMcpWeb` reads pages from the public internet only: every address a name resolves to is checked, the connection goes
to the address that was checked, and every redirect is checked the same way.

### Who may use what

The application decides per message which providers a request gets; the agent can use every tool of those and no other.
gucefChatHub gives a tool source to the accounts it names, only for senders the chat server has verified, and only in
private chats and calls unless the source says otherwise. A server can limit itself too: `gucefMcpCi --read-only`.
Tools that change things are offered only from a source that says `allowChanges`, which a source with content from
outside cannot. `gucefMcpDevices` takes commands only for the capability types it is given (default lights, switches
and media players, which need no spoken confirmation); other devices can be looked at.

### Background tasks

A person asks for a longer job: look into code, find a bug, make a change. The bot starts it with `task_start`,
answers at once and posts the result in the private chat when it is done; in a call it also says so. `task_status`
lists the person's tasks, `task_cancel` stops one.

The job runs as `run_agent_task` of `tools/gucefMcpLocalLlm` (the LLM gateway): TrueForge in its docker sandbox, with
a profile that the gateway machine configures. The gateway answers the call with a task of the MCP tasks extension;
`CDelegatedTasks` follows it with `tasks/get` from the timer of the application, without a thread of its own, and hands
the finished ones out once (`TakeFinished`). With a state file the running tasks are followed again after a restart.

Decisions:

- No second job runner and no new transport: the gateway, its profiles, caller tokens and tasks exist and are used as
  they are. A kind of task is a profile plus a client with the caller token of that profile.
- The profile of chat tasks is files only: it names sources and no tools. A source is a git repository of the
  gateway machine, named in a private sources file there (`--sources-file`); the profile, which an application
  declares, names it only by name. A task gets a copy of the committed files of a revision (`git archive`): no working
  tree, no files git ignores, no `.git`. What it changed is taken as a diff of the copy against the revision, in a
  repository of the task directory the agent never sees and with no git configuration of the system or the user, so
  nothing the agent wrote can make git run a program. The diff is kept as a patch, readable by the service user only,
  in `agent-reviews/` of the log directory of the gateway; nothing is applied anywhere.
- The sandbox has no network, no shell (task mode) and no credentials of the owner; it sees only its scratch directory.
  So a job cannot commit, push, build or read secrets.
- Off by default. Only accounts named in the configuration (`MATRIX_TASK_USERS`), only senders the chat server has
  verified, only in private chats and calls: the report reaches the person who asked and nobody else. One task at a
  time per person; only the owner sees and cancels a task.
- A report is written by an agent and is content from outside. The task tools never give it to the model: it goes to
  the person, and into the history marked `fromOutside`, so a later request that can start tasks or switch devices does
  not see it. The task tools say `CanChangeThings`, so the loop refuses them once a request read content from outside:
  neither a web page nor a report can start a job or a device command.
- A report is cut at 16 KiB; titles at 80 characters. The task text the model writes is at most 16 KiB.

Not implemented:

- Research jobs with web tools: the profile would need the web search server as its upstream, which needs that server
  to declare a profile and accept the token the gateway issues for it.
- Jobs that build or run tests: task mode has no shell. That needs a sandbox image with the build tools and a
  command allow-list of the gateway.
- Applying a change: the owner reviews the patch and applies it with `git apply`.
- Delegation back to a caller and depth limits (item 1 below) for agents that start agents.

## Planned

| Concept | Class | Meaning |
|---|---|---|
| Remote agent | `CMcpToolAgent` | an agent behind an MCP tool |
| Approval | `CIAgentApprovalHook` | ask the person before a tool that changes something |

In order:

1. Delegation, also back to a caller, bounded by depth (3) and the remaining time and tokens. (Long jobs that report
   into the chat or call they came from: Background tasks, above.)
2. Tools that change more than lights, switches and media players (locks, heating, ...). By voice they need a spoken yes
   from an adult; children and guests are refused.
3. Device control (below).
4. Tools over DRN.
5. Voice assistants of other vendors as a way in.

### Who is asking

The account decides the rights. Speaker verification (an interface in `gucefSPEECH` with an engine plugin) covers shared
devices: a phone in other hands, a wall panel. Voices can be recorded or cloned, so a voice match only adds a
requirement; it never grants rights on its own.

### Device control: `gucefDEVICECONTROL`

The pattern of the image codecs (`CIImageCodec`, `CImageCodecRegistry`, `CImageCodecPluginManager`,
`CPluginImageCodecItem`, owned by `CImageGlobal`): the caller uses a registered object, which may delegate to a plugin.

| Class | Role |
|---|---|
| `CIDevice` | one device or sub-device; what it can do is asked through capability interfaces (`CIMediaPlayer`, `CILight`, `CISwitch`, ...) |
| `CDeviceRegistry` | `CORE::CTGlobalONRegistry< CIDevice, MT::CMutex >`: every device by name, whatever serves it |
| `CIDeviceBackend` | a connection to something that has devices; finds them and registers and unregisters them |
| backend factory registry | `CORE::CTAbstractFactoryRegistry`: creates a backend by type name from configuration |
| `CDeviceControlPluginManager` | loads backend plugins, which add their factories |
| `CDeviceControlGlobal` | owns the above |

Backends are plugins of two kinds that look the same to a caller: one that mirrors every device of a Home Assistant
installation over its WebSocket API, and ones that talk to hardware themselves. A device reachable both ways is one
registry entry; configuration says which backend serves it.

Device types and capabilities follow Home Assistant (its core is Apache 2.0; the name and logo are not used beyond saying
it is compatible).

Taken over: its entity domains as capabilities with the same names, device classes, units, commands and state names; a
permanent unique id from the backend, apart from anything a person can rename; configured backend instances with
versioned settings; areas and labels; state changes as events that carry who caused them.

Done differently:

| In Home Assistant | Here |
|---|---|
| automations refer to a renamable `entity_id` | references use a permanent id; a device can be replaced, keeping its role |
| a physical device is a loose set of entities | an explicit tree: device, sub-device (channel, zone), capability |
| state is a string, with `unavailable` and `unknown` as values | typed values; availability and last seen are separate fields |
| a feature bit mask and an untyped attribute bag | typed capability objects that carry their ranges, modes and units |
| a command returns when sent | a command handle: pending, confirmed, failed, timed out |
| speakers group only within one vendor | groups are objects in the registry, native or emulated |
| little beyond administrator or not | every query and command is checked against who asks |
| one blocking integration stalls everything | each backend on its own thread, with a watchdog |
| fixed floors and areas | locations in a hierarchy of any depth |
