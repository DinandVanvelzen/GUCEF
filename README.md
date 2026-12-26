# GUCEF — Galaxy Unlimited Platform

A modular, **Apache 2.0** C++ platform and toolchest for building cross-platform applications, games, desktop tools, asset pipelines, multiplayer backends, enterprise messaging services, IoT integrations, and native AI/MCP tooling from one cohesive mono-repo.

**At a glance:** **41** platform modules · **154** plugins (23 categories) · **2** standalone applications · **65** tool & service directories · **112** test applications · **82** vendored dependencies

[License (Apache 2.0)](LICENSE.txt) · [Contributing](docs/CONTRIBUTING.md) · [About & History](docs/ABOUT.md) · [Architecture](docs/Architecture.pdf) · [Coding Standard](docs/CppCodingStandard.html) · [ProjectGenerator](tools/ProjectGenerator/README.md)

---

## Why GUCEF

- **Apache 2.0 with zero third-party leaks into core:** Zero royalties, zero per-seat fees, and an explicit patent grant. Every third-party dependency lives strictly behind plugin or glue boundaries — platform libraries depend only on other GUCEF platform libraries, making auditing, swapping, and license compliance clean.
- **Broad C++ standard compatibility (C++98 through C++20+) with explicit memory & ABI control:** Platform libraries compile cleanly under modern standards such as **C++20** — using feature-detection macros (`gucef_cpp.h`) to automatically leverage newer language features (such as move semantics, `noexcept`, and `override`) — while remaining **optionally compilable down to C++98** for legacy toolchains. Individual plugins and applications can declare a higher `MinCppStandard` per module. Includes switchable memory allocation, [`MemoryLeakFinder`](tools/MemoryLeakFinder/README.md), and side-by-side multi-version runtime loading via [`gucefLOADER`](platform/gucefLOADER/README.md). Targets Linux (X11, Wayland, headless), Windows, Android, WebAssembly (Emscripten), and embedded (Arduino).
- **Dual-line 3D rendering & cross-engine asset pipeline:** Single-process coexistence of **Ogre 14.6.3** (desktop GL, GLES, WebGL 2) and **OgreNext 3.0** (HLMS PBR, Vulkan, Metal, D3D11, GL3+), with engine-neutral material graphs ([`gucefMATERIAL`](platform/gucefMATERIAL/README.md)), CPU path-traced lightmapping ([`gucefLIGHTBAKE`](platform/gucefLIGHTBAKE/README.md)), and heightfield terrain ([`OgreNextPlugin_GucefTerrain`](plugins/OGRENEXT/OgreNextPlugin_GucefTerrain/README.md)). Eleven importer plugins ingest Unreal, Unity, Godot, Blender, USD, Alembic, Maya, 3ds Max, FBX, glTF, and Assimp assets into a neutral intermediate model — paired with GPU texture compression (ASTC, BC7, ETC, Squish, BC6H, KTX1/2, DDS), [`gucefASSETSTORE`](platform/gucefASSETSTORE/README.md), and [`AssetWorkbench`](tools/AssetWorkbench/README.md) (rigging, animation, effects, automated photobooth capture, sprite sheets, pack design, and MCP tooling).
- **Character rigging & game AI:** [`gucefANIMATION`](platform/gucefANIMATION/README.md) provides animation graphs, state machines, 1D/2D blend spaces, Two-Bone/Full-Body/Foot IK, Control Rig procedural graphs, RigLogic RBF & ML joint evaluation, muscle-space clips, cloth/hair data, and auto-retargeting. [`gucefBEHAVETREE`](platform/gucefBEHAVETREE/README.md) provides Behavior Trees, Blackboards, and an Environment Query System (EQS).
- **Encrypted data replication, multiplayer, identity & self-hosted patching:** [`gucefDRN`](platform/gucefDRN/README.md) delivers authenticated, encrypted networking over pluggable channels (including EOS P2P and relays), delta-replicated data grids and published tables, resumable bulk transfers, deterministic lockstep sequencing with desync detection, RPC transport, and remote VFS sharing. [`gucefMULTIPLAY`](platform/gucefMULTIPLAY/README.md) adds lobbies, listings, chat, bans, integrity checks, a standalone/embeddable [`gucefLOBBYSERVER`](apps/gucefLOBBYSERVER/), and signed asynchronous turn-based matches (including play-by-email). [`gucefAUTH`](platform/gucefAUTH/README.md) covers OAuth 2.0/OIDC, OpenID 2.0, Steam, EOS, Android, and account linking. [`gucefPATCHER`](platform/gucefPATCHER/README.md), [`Launcher`](tools/Launcher/README.md), and [`gucefPRODMAN`](platform/gucefPRODMAN/README.md) complete self-hosted distribution.
- **Four swappable GUI backends & vector graph boards:** [`gucefGUI`](platform/gucefGUI/README.md) unifies widgets, forms, theming, editable data grids, charts, layout linting (`CLayoutLint`), and headless pixel-parity testing across **RmlUi**, **Dear ImGui**, **MyGUI**, and **CEGUI** (over OpenGL, Ogre, and OgreNext). [`gucefVECTORGFX`](platform/gucefVECTORGFX/README.md) adds vector drawing and interactive node/connector boards, and [`gucefGAMEGUI`](platform/gucefGAMEGUI/README.md), [`gucefAUTHGUI`](platform/gucefAUTHGUI/README.md), and [`gucefPRODMANGUI`](platform/gucefPRODMANGUI/README.md) provide ready-made multi-user, login, and launcher forms.
- **Real-time audio, built-in VoIP & video:** [`gucefAUDIO`](platform/gucefAUDIO/README.md) combines a multi-bus mixer, 11 built-in DSP effects, 3D panning with Doppler, codec plugins (FLAC, MP3, Ogg, Opus, WAV, AU), and a built-in Opus/RTP voice/intercom path (adaptive jitter buffer, VAD, acoustic echo cancellation, noise suppression). [`gucefVIDEO`](platform/gucefVIDEO/README.md) adds WebM (VP8/VP9 + Opus) and Smacker playback and async transcoding.
- **Unified Virtual File System & signed asset packs:** [`gucefVFS`](platform/gucefVFS/README.md) exposes local folders, ZIP/libarchive bundles, AWS S3, Git, remote DRN shares, Unity packages, ISO 9660, CUE/BIN, CFB, VP, ITV, and patch repositories behind one async, block-cached path tree — paired with [`gucefGUPPACK`](platform/gucefGUPPACK/README.md) for fast block-based, compressed (LZ4/Zstd/Zlib), cryptographically signed, encrypted, split, and delta-patchable packs.
- **Enterprise messaging, data, IoT & native C++ AI/MCP:** [`gucefPUBSUB`](platform/gucefPUBSUB/README.md) unifies Kafka, Redis Cluster, AWS SNS/SQS, the FIX financial protocol, MSMQ, UDP, Web/WebSockets, and VFS storage with [`pubsub2pubsub`](tools/pubsub2pubsub/README.md). Includes PostgreSQL, Apache Parquet & XLSX table codecs, exact decimal and big-integer arithmetic, MIME mail (SMTP/POP3/IMAP with STARTTLS & OAuth 2.0/SCRAM), Kaitai Struct binary schema parsing, smart-device control ([`gucefDEVICECONTROL`](platform/gucefDEVICECONTROL/README.md)), native C++ LLM tool-loop agents ([`gucefAGENTIC`](platform/gucefAGENTIC/README.md)), speech & voiceprint verification ([`gucefSPEECH`](platform/gucefSPEECH/README.md)), Real-ESRGAN upscaling ([`imgupscalepluginNCNN`](plugins/IMAGE/imgupscalepluginNCNN/README.md)), and six MCP servers.
- **Automated meta-build & test discipline:** [`ProjectGenerator`](tools/ProjectGenerator/README.md) emits CMake, Premake 4/5, Android.mk, Visual Studio, and CI definitions from minimal `ModuleInfo.xml` files (with Cargo, Conan, Debian, RPM, Maven, and NuGet plugins), backed by **112 dedicated test applications**.

### Broad C++ Standard Compatibility (C++98 through C++20+)

GUCEF is not locked to an old C++ dialect. Its `platform/` libraries compile cleanly under modern standards such as **C++17 and C++20**, using feature-detection macros (`gucef_cpp.h`) to leverage newer language features (such as move semantics, `noexcept`, and `override`) whenever built with a newer compiler — while individual plugins and applications can specify a higher `MinCppStandard` where appropriate. At the same time, keeping optional backwards compatibility all the way down to **C++98** solves a real enterprise constraint: in FinTech and healthcare, production systems can often only move as fast as their oldest, slowest-to-migrate components, and upgrading compilers across large, regulated estates carries significant risk, unknowns, and scheduling cost. Optional C++98 compatibility makes onboarding as painless as possible — letting teams tap immediately into modern capabilities (encryption, cloud pub/sub, Parquet/XLSX, Web/HTTP/MCP, multi-backend GUIs, and modern networking) without waiting on a big-bang compiler migration, and upgrade C++ standards as their own schedules allow.

---

## Mono-Repo Layout

| Directory | Purpose |
|---|---|
| `platform/` | Core portable libraries and plugin interfaces (zero direct third-party dependencies) |
| `plugins/` | Optional runtime plugins organized into 23 subsystem categories |
| `apps/` | Standalone end-user and server applications built on the platform |
| `tools/` | Services, asset tools, MCP servers, build generators, and diagnostics |
| `tests/` | Dedicated test applications covering platform modules, plugins, and tools |
| `dependencies/` | Vendored third-party libraries consumed exclusively by plugins and glue modules |
| `projects/` | ProjectGenerator configurations and generated build/IDE scripts |
| `common/bin/` | Build outputs and runtime binaries (kept separate from source trees) |
| `docs/` | Architecture docs, coding standard, contributor guide, and [project background](docs/ABOUT.md) |

---

## Building & Project Generation

Build files (CMake, Premake 4/5, Android.mk, and CI workflows) are generated automatically by [`ProjectGenerator`](tools/ProjectGenerator/README.md) from each module's `ModuleInfo.xml` manifest — edit the inputs and regenerate rather than hand-editing generated files.

- **CMake Presets (`CMakePresets.json`):** Preconfigured presets cover Visual Studio (x64), ClangCL (x64), Ninja (x64), Emscripten (WebAssembly), and Android (`arm64-v8a`).
- **Platform helper scripts (`projects/CMake/`):** Follow the naming scheme:
  `RunCMake_<Shared|Static>_<IDE>_<OS>[_<Debug|Release>]_<Target>.<sh|bat>`
  - Example: `RunCMake_Shared_CodeBlocks_Unix_Debug_pubsub2pubsub.sh` configures a shared-library debug build targeting [`pubsub2pubsub`](tools/pubsub2pubsub/README.md).
  - All compiled output is placed under `common/bin/`, keeping source folders clean. Deleting `common/bin/` resets stale build artifacts safely.

---

## Platform Libraries (41)

Every platform module links to its own `README.md`.

### Core, Runtime, Math & Compute
| Module | Description |
|---|---|
| [`gucefMT`](platform/gucefMT/README.md) | Threads, locks, and inter-thread primitives; lowest module in the platform dependency stack |
| [`gucefCORE`](platform/gucefCORE/README.md) | Base runtime: OS abstraction, plugin manager, eventing, task manager, logging, metrics, `CDataNode`, variants, JSON Schema, exact decimal/big-int, codecs, tables |
| [`gucefLOADER`](platform/gucefLOADER/README.md) | Launches applications from an installed platform tree supporting multiple side-by-side versions |
| [`gucefKAITAI`](platform/gucefKAITAI/README.md) | Kaitai Struct binary schema parser implemented as a `CDataNode` data-store codec |
| [`gucefMATH`](platform/gucefMATH/README.md) | Vectors, matrices, quaternions, transforms, fixed-point types, splines, linear algebra, noise, FFT, spherical harmonics, SIMD |
| [`gucefGEOMETRY`](platform/gucefGEOMETRY/README.md) | 2D/3D shapes, intersection/distance tests, GJK/EPA, BVH, octree, kd-tree, grids, ray casting, triangulation, hulls, transform trees |
| [`gucefCOMPUTE`](platform/gucefCOMPUTE/README.md) | Backend-neutral compute buffers, kernels, command lists, queues, and fences (CPU backend built in; additional backends via plugins) |

### Media, Rendering Data & Authoring
| Module | Description |
|---|---|
| [`gucefIMAGE`](platform/gucefIMAGE/README.md) | Pixel maps, image containers, built-in codecs (GUPIMG, PNG, DDS, KTX), mip chains, cubemap prefilter, block compression, sprite sheets, upscaling registries |
| [`gucefAUDIO`](platform/gucefAUDIO/README.md) | Playback, capture, multi-bus mixer, 11 DSP effects, 3D panning/Doppler, codec/driver registries, and Opus/RTP voice/intercom pipeline |
| [`gucefVIDEO`](platform/gucefVIDEO/README.md) | Video decoding, playback, and async transcoding with C-interface codec plugins and `gucefAUDIO` sync |
| [`gucefMATERIAL`](platform/gucefMATERIAL/README.md) | Engine-neutral materials, material graphs, atmosphere, clouds, fog, LTC area lights, IES profiles, subsurface profiles, and color grading |
| [`gucefLIGHTBAKE`](platform/gucefLIGHTBAKE/README.md) | UV atlas generation, CPU path-traced lightmaps with denoising/dilation, light probe fields, and reflection probe baking |
| [`gucefSFX`](platform/gucefSFX/README.md) | Engine-independent special effect, foliage, gas, impostor, instance batch, and level sequence definitions |
| [`gucefVECTORGFX`](platform/gucefVECTORGFX/README.md) | Vector graphics, anti-aliased rasterizing, tessellation, `.gupvgfx` drawings, and interactive node/connector board engine |

### GUI, Input & Platform Glue
| Module | Description |
|---|---|
| [`gucefGUI`](platform/gucefGUI/README.md) | Uniform widget, form, layout, font, grid, chart, diagram, menu, tooltip, help, and theming interface over pluggable GUI/window drivers |
| [`gucefGAMEGUI`](platform/gucefGAMEGUI/README.md) | Prebaked `gucefGUI` forms for server browsers, lobbies, chat, player profiles, match lists, and turn-wait overlays |
| [`gucefAUTHGUI`](platform/gucefAUTHGUI/README.md) | `gucefGUI` login window, linked accounts, and account settings forms on top of `gucefAUTH` |
| [`gucefPRODMANGUI`](platform/gucefPRODMANGUI/README.md) | Prebaked `gucefGUI` forms for launcher products and self-update flows on top of `gucefPRODMAN` |
| [`gucefDRNUTILSGUI`](platform/gucefDRNUTILSGUI/README.md) | `gucefGUI` forms for viewing and controlling remote job schedulers and task managers on top of `gucefDRNUTILS` |
| [`gucefINPUT`](platform/gucefINPUT/README.md) | Keyboard, mouse, touch, gamepad mapping database, haptics, virtual devices, and action maps over pluggable drivers |
| [`gucefANDROIDGLUE`](platform/gucefANDROIDGLUE/README.md) | Bridges Android `android_app` activity lifecycle, window, and input events to GUCEF applications |

### Animation, AI, Agentic & Speech
| Module | Description |
|---|---|
| [`gucefANIMATION`](platform/gucefANIMATION/README.md) | Skeletons, clips, muscle-space decoding, animation graphs, state machines, blend spaces, IK, Control Rig, RigLogic/ML, cloth/hair data, and auto-retargeting |
| [`gucefBEHAVETREE`](platform/gucefBEHAVETREE/README.md) | Document-driven Behavior Trees, Blackboards, Decorators, Services, and Environment Query System (EQS) |
| [`gucefAGENTIC`](platform/gucefAGENTIC/README.md) | Native C++ LLM agents with tool-call loops, model gateways, MCP tool consumption, session persistence, and delegated tasks |
| [`gucefSPEECH`](platform/gucefSPEECH/README.md) | Speech recognition (STT), speech synthesis (TTS), sentence splitting, spoken conversations, and voiceprint speaker verification |

### Storage, Assets & Distribution
| Module | Description |
|---|---|
| [`gucefVFS`](platform/gucefVFS/README.md) | Unified virtual path tree over local folders, archives, cloud storage, and remote shares with async block caching |
| [`gucefGUPPACK`](platform/gucefGUPPACK/README.md) | Block-based bundle format with optional compression, cryptographic signing, encryption, split volumes, and delta patch packs |
| [`gucefASSETSTORE`](platform/gucefASSETSTORE/README.md) | Asset pack catalog, downloads, ingest, content analysis, classification, license metadata, revisions, adjustments, and agent tools |
| [`gucefPATCHER`](platform/gucefPATCHER/README.md) | Signed release publisher and delta update engine for bringing installed applications up to target versions |
| [`gucefPRODMAN`](platform/gucefPRODMAN/README.md) | Product catalog, install/update coordination, launching, store integrations, and entitlements |

### Networking, Multiplayer, Identity & Messaging
| Module | Description |
|---|---|
| [`gucefCOMCORE`](platform/gucefCOMCORE/README.md) | TCP/UDP sockets, DNS cache, TLS client layer, RTT probes, service discovery (mDNS/SSDP), geolocation, and database client interfaces |
| [`gucefCOM`](platform/gucefCOM/README.md) | Standardized protocols: MIME mail (SMTP/POP3/IMAP with SASL/OAuth 2.0), IRC, MCP, JSON-RPC, StatsD, STUN, UPnP |
| [`gucefWEB`](platform/gucefWEB/README.md) | Pluggable HTTP/HTTPS client, routed HTTP server, cookies, Server-Sent Events, WebSockets, MCP over HTTP, and DevTools browser automation |
| [`gucefPUBSUB`](platform/gucefPUBSUB/README.md) | Uniform publish/subscribe client, topic, and message interface with pluggable broker and transport backends |
| [`gucefDRN`](platform/gucefDRN/README.md) | Encrypted, authenticated data replication networking over pluggable channels: data grids, published tables, bulk transfers, lockstep, RPC, and relays |
| [`gucefDRNUTILS`](platform/gucefDRNUTILS/README.md) | Remote service kit for inspecting and controlling job schedulers and task managers over RPC and DRN tables |
| [`gucefSMDRN`](platform/gucefSMDRN/README.md) | Skeleton declarations for sector-managed spatial partitioning on top of `gucefDRN` |
| [`gucefMULTIPLAY`](platform/gucefMULTIPLAY/README.md) | Identity, live and asynchronous lobbies, standalone/embeddable lobby server, listings, chat, bans, integrity checks, and signed turn-based matches |
| [`gucefAUTH`](platform/gucefAUTH/README.md) | External identity authentication (OAuth 2.0, OIDC, OpenID 2.0, platform SDKs), sealed credential stores, and multi-provider account linking |

### Hardware & IoT
| Module | Description |
|---|---|
| [`gucefDEVICECONTROL`](platform/gucefDEVICECONTROL/README.md) | Registry of lights, switches, sensors, and media players with typed capabilities, access policies, watchdogs, and MCP device tools |
| [`gucefARDUINO`](platform/gucefARDUINO/README.md) | Minimal platform target supporting embedded Arduino sketches |

---

## Plugins (154 across 23 categories)

Every plugin links to its `README.md` (or directory when no README file exists).

### ANIMATION (2)
- [`animpluginOGRE`](plugins/ANIMATION/animpluginOGRE/README.md) — Connects `gucefANIMATION` runtime playback to Ogre 1.x
- [`animpluginOGRENEXT`](plugins/ANIMATION/animpluginOGRENEXT/README.md) — Connects `gucefANIMATION` runtime playback to OgreNext 3.0

### ASSETS (14)
- **Cookers:** [`assetcookerOGRE`](plugins/ASSETS/assetcookerOGRE/README.md) (Ogre 1.x cooker) · [`assetcookerOGRENEXT`](plugins/ASSETS/assetcookerOGRENEXT/README.md) (OgreNext 3.0 cooker) · [`assetcookerOGRECOMMON`](plugins/ASSETS/assetcookerOGRECOMMON/README.md) (shared Ogre cooker logic)
- **Importers:** [`assetpluginABC`](plugins/ASSETS/assetpluginABC/README.md) (Alembic) · [`assetpluginASSIMP`](plugins/ASSETS/assetpluginASSIMP/README.md) (Assimp) · [`assetpluginBLEND`](plugins/ASSETS/assetpluginBLEND/README.md) (Blender) · [`assetpluginFBX`](plugins/ASSETS/assetpluginFBX/README.md) (FBX) · [`assetpluginGLTF`](plugins/ASSETS/assetpluginGLTF/README.md) (glTF 2.0) · [`assetpluginGODOT`](plugins/ASSETS/assetpluginGODOT/README.md) (Godot) · [`assetpluginMAX`](plugins/ASSETS/assetpluginMAX/README.md) (3ds Max) · [`assetpluginMAYA`](plugins/ASSETS/assetpluginMAYA/README.md) (Maya) · [`assetpluginUNITY`](plugins/ASSETS/assetpluginUNITY/README.md) (Unity) · [`assetpluginUNREAL`](plugins/ASSETS/assetpluginUNREAL/README.md) (Unreal) · [`assetpluginUSD`](plugins/ASSETS/assetpluginUSD/README.md) (OpenUSD)

### AUDIO (9)
- **Codecs:** [`audiocodecpluginAU`](plugins/AUDIO/audiocodecpluginAU/README.md) (Sun/NeXT `.au`) · [`audiocodecpluginFLAC`](plugins/AUDIO/audiocodecpluginFLAC/README.md) (FLAC) · [`audiocodecpluginMP3`](plugins/AUDIO/audiocodecpluginMP3/README.md) (MP3) · [`audiocodecpluginOGG`](plugins/AUDIO/audiocodecpluginOGG/README.md) (Ogg Vorbis) · [`audiovoicecodecOPUS`](plugins/AUDIO/audiovoicecodecOPUS/README.md) (Opus voice codec)
- **Drivers:** [`audiodriverAAUDIO`](plugins/AUDIO/audiodriverAAUDIO/README.md) (Android AAudio) · [`audiodriverALSA`](plugins/AUDIO/audiodriverALSA/README.md) (Linux ALSA) · [`audiodriverWASAPI`](plugins/AUDIO/audiodriverWASAPI/README.md) (Windows WASAPI) · [`audiodriverWEBAUDIO`](plugins/AUDIO/audiodriverWEBAUDIO/README.md) (Web Audio / Emscripten)

### AUTH (3)
- [`authpluginANDROID`](plugins/AUTH/authpluginANDROID/README.md) (Play Games, Credential Manager, Login with Amazon, Custom Tabs) · [`authpluginEOS`](plugins/AUTH/authpluginEOS/README.md) (Epic Online Services) · [`authpluginSTEAM`](plugins/AUTH/authpluginSTEAM/README.md) (Steam client & Steam OpenID)

### COMCORE (5)
- **Networking & Geo:** [`comcorepluginDBL`](plugins/COMCORE/comcorepluginDBL/README.md) (Myricom DBL driver info) · [`comcorepluginGEOOSM`](plugins/COMCORE/comcorepluginGEOOSM/README.md) (OpenStreetMap geolocation) · [`comcorepluginUPNP`](plugins/COMCORE/comcorepluginUPNP/README.md) (UPnP IGD port mapping via miniupnpc)
- **Database Backends:** [`dbpluginPOSTGRESQL`](plugins/COMCORE/dbpluginPOSTGRESQL/README.md) (PostgreSQL via `libpq`) · [`dbpluginVFSTABLES`](plugins/COMCORE/dbpluginVFSTABLES/README.md) (VFS-backed tabular database)

### COMPUTE (1)
- [`computebridgeMATH`](plugins/COMPUTE/computebridgeMATH/README.md) — Bridges `gucefMATH` batch kernels onto `gucefCOMPUTE`

### CORE (12)
- **Compression, Crypto & Hashing:** [`codecspluginLZ4`](plugins/CORE/codecspluginLZ4/README.md) · [`codecspluginMONOCYPHER`](plugins/CORE/codecspluginMONOCYPHER/README.md) · [`codecspluginOPENSSL`](plugins/CORE/codecspluginOPENSSL/README.md) · [`codecspluginSTBRUMMEHASH`](plugins/CORE/codecspluginSTBRUMMEHASH/README.md) (CRC32/MD5/SHA1/SHA3/SHA256/Keccak) · [`codecspluginZLIB`](plugins/CORE/codecspluginZLIB/README.md) · [`codecspluginZSTD`](plugins/CORE/codecspluginZSTD/README.md)
- **DataNode (DStore) Codecs:** [`dstorepluginJSONPARSER`](plugins/CORE/dstorepluginJSONPARSER/README.md) (JSON) · [`dstorepluginPARSIFALXML`](plugins/CORE/dstorepluginPARSIFALXML/README.md) (XML) · [`dstorepluginPROTOBUF`](plugins/CORE/dstorepluginPROTOBUF/README.md) (Protocol Buffers) · [`dstorepluginYAML`](plugins/CORE/dstorepluginYAML/README.md) (YAML)
- **Table Codecs:** [`tablecodecpluginPARQUET`](plugins/CORE/tablecodecpluginPARQUET/README.md) (Apache Parquet) · [`tablecodecpluginXLSX`](plugins/CORE/tablecodecpluginXLSX/README.md) (Excel XLSX)

### DEVICECONTROL (3)
- [`devicecontrolpluginHOMEASSISTANT`](plugins/DEVICECONTROL/devicecontrolpluginHOMEASSISTANT/README.md) (Home Assistant) · [`devicecontrolpluginRUSSOUND`](plugins/DEVICECONTROL/devicecontrolpluginRUSSOUND/README.md) (Russound) · [`devicecontrolpluginWIIM`](plugins/DEVICECONTROL/devicecontrolpluginWIIM/README.md) (WiiM)

### DRN (1)
- [`drnchannelpluginEOSP2P`](plugins/DRN/drnchannelpluginEOSP2P/README.md) — Carries `gucefDRN` packets over Epic Online Services P2P

### GUI (26)
- **Fonts:** [`fontpluginFREETYPE`](plugins/GUI/fontpluginFREETYPE/README.md) (FreeType TrueType/OpenType rasterizer)
- **Window & Render Context Drivers:** [`guidriverNull`](plugins/GUI/guidriverNull/README.md) · [`guidriverEGL`](plugins/GUI/guidriverEGL/README.md) · [`guidriverWin32`](plugins/GUI/guidriverWin32/README.md) · [`guidriverWin32GL`](plugins/GUI/guidriverWin32GL/README.md) · [`guidriverWin32D3D9`](plugins/GUI/guidriverWin32D3D9/README.md) · [`guidriverXWinGL`](plugins/GUI/guidriverXWinGL/README.md) · [`guidriverWAYLAND`](plugins/GUI/guidriverWAYLAND/README.md) · [`guidriverAndroidGLES`](plugins/GUI/guidriverAndroidGLES/README.md) · [`guidriverEmscripten`](plugins/GUI/guidriverEmscripten/README.md) · [`guidriverOgre`](plugins/GUI/guidriverOgre/README.md) · [`guidriverOgreNext`](plugins/GUI/guidriverOgreNext/README.md)
- **RmlUi Backends:** [`guidriverRmlUI`](plugins/GUI/guidriverRmlUI/README.md) · [`guidriverRmlUIOpenGL`](plugins/GUI/guidriverRmlUIOpenGL/README.md) · [`guidriverRmlUIOgre`](plugins/GUI/guidriverRmlUIOgre/README.md) · [`guidriverRmlUIOgreNext`](plugins/GUI/guidriverRmlUIOgreNext/README.md)
- **Dear ImGui Backends:** [`guidriverImGui`](plugins/GUI/guidriverImGui/README.md) · [`guidriverImGuiOpenGL`](plugins/GUI/guidriverImGuiOpenGL/README.md) · [`guidriverImGuiOgre`](plugins/GUI/guidriverImGuiOgre/README.md) · [`guidriverImGuiOgreNext`](plugins/GUI/guidriverImGuiOgreNext/README.md)
- **MyGUI Backends:** [`guidriverMyGUI`](plugins/GUI/guidriverMyGUI/README.md) · [`guidriverMyGUIOpenGL`](plugins/GUI/guidriverMyGUIOpenGL/README.md) · [`guidriverMyGUIOgre`](plugins/GUI/guidriverMyGUIOgre/README.md)
- **CEGUI Backends:** [`guidriverCEGUI`](plugins/GUI/guidriverCEGUI/README.md) · [`guidriverCEGUIOpenGL`](plugins/GUI/guidriverCEGUIOpenGL/README.md) · [`guidriverCEGUIOgre`](plugins/GUI/guidriverCEGUIOgre/README.md)

### IMAGE (11)
- **GPU Texture Compression:** [`imgcompresspluginASTCENC`](plugins/IMAGE/imgcompresspluginASTCENC/README.md) (ASTC) · [`imgcompresspluginBC7ENC`](plugins/IMAGE/imgcompresspluginBC7ENC/README.md) (BC7) · [`imgcompresspluginETCPAK`](plugins/IMAGE/imgcompresspluginETCPAK/README.md) (ETC) · [`imgcompresspluginSQUISH`](plugins/IMAGE/imgcompresspluginSQUISH/README.md) (DXT/BC1–3)
- **Image Codecs:** [`imgpluginDEVIL`](plugins/IMAGE/imgpluginDEVIL/README.md) · [`imgpluginFLIC`](plugins/IMAGE/imgpluginFLIC/README.md) · [`imgpluginFreeImage`](plugins/IMAGE/imgpluginFreeImage/README.md) · [`imgpluginITV`](plugins/IMAGE/imgpluginITV/README.md) · [`imgpluginJPEG`](plugins/IMAGE/imgpluginJPEG/) · [`imgpluginWEBP`](plugins/IMAGE/imgpluginWEBP/)
- **Neural Upscaling:** [`imgupscalepluginNCNN`](plugins/IMAGE/imgupscalepluginNCNN/README.md) (Real-ESRGAN on ncnn)

### INPUT (8)
- [`inputdriverANDROID`](plugins/INPUT/inputdriverANDROID/README.md) · [`inputdriverDIRECTINPUT8`](plugins/INPUT/inputdriverDIRECTINPUT8/README.md) · [`inputdriverEMSCRIPTEN`](plugins/INPUT/inputdriverEMSCRIPTEN/README.md) · [`inputdriverEVDEV`](plugins/INPUT/inputdriverEVDEV/README.md) · [`inputdriverMSWINMSG`](plugins/INPUT/inputdriverMSWINMSG/README.md) · [`inputdriverOIS`](plugins/INPUT/inputdriverOIS/README.md) · [`inputdriverWAYLAND`](plugins/INPUT/inputdriverWAYLAND/README.md) · [`inputdriverXWINMSG`](plugins/INPUT/inputdriverXWINMSG/README.md)

### MULTIPLAY (3)
- [`lobbyservicepluginEOS`](plugins/MULTIPLAY/lobbyservicepluginEOS/README.md) (Epic Online Services lobbies) · [`matchprovidermail`](plugins/MULTIPLAY/matchprovidermail/README.md) (asynchronous turn-based matches over e-mail) · [`notifysinkpluginDESKTOP`](plugins/MULTIPLAY/notifysinkpluginDESKTOP/README.md) (desktop turn notifications)

### OGRE (3)
- [`OgreCodec_GucefIMAGE`](plugins/OGRE/OgreCodec_GucefIMAGE/README.md) · [`OgrePlugin_GucefParticleFX`](plugins/OGRE/OgrePlugin_GucefParticleFX/README.md) · [`OgrePlugin_GucefVFS`](plugins/OGRE/OgrePlugin_GucefVFS/README.md)

### OGRENEXT (4)
- [`OgreNextCodec_GucefIMAGE`](plugins/OGRENEXT/OgreNextCodec_GucefIMAGE/README.md) · [`OgreNextPlugin_GucefParticleFX`](plugins/OGRENEXT/OgreNextPlugin_GucefParticleFX/README.md) · [`OgreNextPlugin_GucefTerrain`](plugins/OGRENEXT/OgreNextPlugin_GucefTerrain/README.md) · [`OgreNextPlugin_GucefVFS`](plugins/OGRENEXT/OgreNextPlugin_GucefVFS/README.md)

### PRODMAN (2)
- [`prodmanpluginEPIC`](plugins/PRODMAN/prodmanpluginEPIC/README.md) (Epic Games launcher integration) · [`prodmanpluginSTEAM`](plugins/PRODMAN/prodmanpluginSTEAM/README.md) (Steam client integration)

### PROJECTGEN (8)
- [`ProjectGenCargoPackages`](plugins/PROJECTGEN/ProjectGenCargoPackages/README.md) · [`ProjectGenConanPackages`](plugins/PROJECTGEN/ProjectGenConanPackages/README.md) · [`ProjectGenDebianPackages`](plugins/PROJECTGEN/ProjectGenDebianPackages/README.md) · [`ProjectGenDependsFilter`](plugins/PROJECTGEN/ProjectGenDependsFilter/README.md) · [`ProjectGenMavenPackages`](plugins/PROJECTGEN/ProjectGenMavenPackages/README.md) · [`ProjectGenNuGetPackages`](plugins/PROJECTGEN/ProjectGenNuGetPackages/README.md) · [`ProjectGenRpmPackages`](plugins/PROJECTGEN/ProjectGenRpmPackages/README.md) · [`ProjectGenVSImporter`](plugins/PROJECTGEN/ProjectGenVSImporter/README.md)

### PUBSUB (10)
- [`pubsubpluginAWSSNS`](plugins/PUBSUB/pubsubpluginAWSSNS/README.md) · [`pubsubpluginAWSSQS`](plugins/PUBSUB/pubsubpluginAWSSQS/README.md) · [`pubsubpluginFIX`](plugins/PUBSUB/pubsubpluginFIX/README.md) · [`pubsubpluginKAFKA`](plugins/PUBSUB/pubsubpluginKAFKA/README.md) · [`pubsubpluginMSMQ`](plugins/PUBSUB/pubsubpluginMSMQ/README.md) · [`pubsubpluginREDISCLUSTER`](plugins/PUBSUB/pubsubpluginREDISCLUSTER/README.md) · [`pubsubpluginSTORAGE`](plugins/PUBSUB/pubsubpluginSTORAGE/README.md) · [`pubsubpluginTEST`](plugins/PUBSUB/pubsubpluginTEST/README.md) · [`pubsubpluginUDP`](plugins/PUBSUB/pubsubpluginUDP/README.md) · [`pubsubpluginWEB`](plugins/PUBSUB/pubsubpluginWEB/README.md)

### SHARED (9)
Shared glue libraries owning state used across multiple plugins:
- [`pluginglueAWSSDK`](plugins/SHARED/pluginglueAWSSDK/README.md) · [`pluginglueEOS`](plugins/SHARED/pluginglueEOS/README.md) · [`pluginglueEPIC`](plugins/SHARED/pluginglueEPIC/README.md) · [`pluginglueOGRE`](plugins/SHARED/pluginglueOGRE/README.md) · [`pluginglueOGRECOMMON`](plugins/SHARED/pluginglueOGRECOMMON/README.md) · [`pluginglueOGRENEXT`](plugins/SHARED/pluginglueOGRENEXT/README.md) · [`pluginglueOPENAI`](plugins/SHARED/pluginglueOPENAI/README.md) · [`pluginglueSTEAM`](plugins/SHARED/pluginglueSTEAM/README.md) · [`pluginglueWAYLAND`](plugins/SHARED/pluginglueWAYLAND/README.md)

### SPEECH (3)
- [`speechpluginOPENAI`](plugins/SPEECH/speechpluginOPENAI/README.md) · [`speechpluginVOICEPRINT`](plugins/SPEECH/speechpluginVOICEPRINT/README.md) · [`speechpluginZONOS`](plugins/SPEECH/speechpluginZONOS/README.md)

### VFS (13)
- [`vfspluginAWSS3`](plugins/VFS/vfspluginAWSS3/README.md) · [`vfspluginCFB`](plugins/VFS/vfspluginCFB/README.md) · [`vfspluginCUEBIN`](plugins/VFS/vfspluginCUEBIN/README.md) · [`vfspluginDRN`](plugins/VFS/vfspluginDRN/README.md) · [`vfspluginGIT`](plugins/VFS/vfspluginGIT/README.md) · [`vfspluginGUPPACK`](plugins/VFS/vfspluginGUPPACK/README.md) · [`vfspluginISO9660`](plugins/VFS/vfspluginISO9660/README.md) · [`vfspluginITV`](plugins/VFS/vfspluginITV/README.md) · [`vfspluginLIBARCHIVE`](plugins/VFS/vfspluginLIBARCHIVE/README.md) · [`vfspluginPATCHER`](plugins/VFS/vfspluginPATCHER/README.md) · [`vfspluginUNITYPACKAGE`](plugins/VFS/vfspluginUNITYPACKAGE/README.md) · [`vfspluginVP`](plugins/VFS/vfspluginVP/README.md) · [`vfspluginZIP`](plugins/VFS/vfspluginZIP/README.md)

### VIDEO (2)
- [`videocodecpluginSMK`](plugins/VIDEO/videocodecpluginSMK/README.md) (Smacker) · [`videocodecpluginWEBM`](plugins/VIDEO/videocodecpluginWEBM/README.md) (WebM VP8/VP9 + Opus)

### WEB (2)
- [`httpclientpluginCURL`](plugins/WEB/httpclientpluginCURL/README.md) (libcurl HTTP/HTTPS client) · [`webviewpluginNULL`](plugins/WEB/webviewpluginNULL/README.md) (null webview stub)

---

## Applications (2)

- [`gucefLOBBYSERVER`](apps/gucefLOBBYSERVER/) — Standalone lobby server for `gucefMULTIPLAY` (embeddable inside a game or run independently)
- [`gucefPRODMANAPP`](apps/gucefPRODMANAPP/) — Product management application built on `gucefPRODMAN`

---

## Tools & Services

### Asset Pipeline & Workbench
- [`AssetConverter`](tools/AssetConverter/README.md) & [`AssetConverterLib`](tools/AssetConverterLib/README.md) — CLI and library converting source asset packs into engine-neutral intermediates and cooked runtime outputs
- [`AssetStoreConverterHook`](tools/AssetStoreConverterHook/README.md) — Connects the asset converter pipeline and headless contact-sheet captures to `gucefASSETSTORE`
- [`AssetStoreService`](tools/AssetStoreService/README.md) — Serves `gucefASSETSTORE` to paired devices over `gucefDRNUTILS`
- [`AssetToolsMcp`](tools/AssetToolsMcp/README.md) — Exposes `gucefASSETSTORE` tool sets as an MCP server
- [`AssetWorkbench`](tools/AssetWorkbench/README.md) & [`AssetWorkbenchLib`](tools/AssetWorkbenchLib/README.md) — Desktop workbench for catalog browsing, import, rigging, animation, effects, photobooth captures, and pack design
- [`AssetWorkbenchStageOGRE`](tools/AssetWorkbenchStageOGRE/README.md) & [`AssetWorkbenchStageOGRENEXT`](tools/AssetWorkbenchStageOGRENEXT/README.md) — Ogre 1.x and OgreNext 3.0 viewport stage backends
- [`ImageConvertor`](tools/ImageConvertor/README.md) — CLI image converter across `gucefIMAGE` codecs
- [`itvExporter`](tools/itvExporter/README.md) — Lists, extracts, and converts ITV archives and media through the VFS
- [`GucefArchiver`](tools/GucefArchiver/README.md) — Lists, extracts, creates, and patches archives through any VFS plugin

### Agentic, Chat & MCP Servers
- [`gucefChatHub`](tools/gucefChatHub/README.md) — Multi-model LLM bot hub for chat servers
- [`gucefLabLink`](tools/gucefLabLink/README.md) — Automated link daemon connecting local machines to a k3s cluster
- [`gucefMcpCi`](tools/gucefMcpCi/README.md) — MCP server exposing repository build matrices to CI
- [`gucefMcpDevices`](tools/gucefMcpDevices/README.md) — MCP server exposing `gucefDEVICECONTROL` tools over streamable HTTP
- [`gucefMcpEcho`](tools/gucefMcpEcho/README.md) — Minimal example MCP server
- [`gucefMcpImage`](tools/gucefMcpImage/README.md) — MCP server wrapping `stable-diffusion.cpp` image generation
- [`gucefMcpLocalLlm`](tools/gucefMcpLocalLlm/README.md) — MCP server for delegating tasks to local LLM servers
- [`gucefMcpWeb`](tools/gucefMcpWeb/README.md) — MCP server for web search (SearXNG) and policy-gated page fetching

### Patching, Launching & Distribution
- [`Launcher`](tools/Launcher/README.md) — Product launcher and updater displaying a signed content pack rail with install, update, and play
- [`GUPPatchingService`](tools/GUPPatchingService/README.md) — Headless background updater driven by `gucefPRODMAN`
- [`PatchSetGenerator`](tools/PatchSetGenerator/README.md) — CLI release publisher for `gucefPATCHER`
- [`PackageUpgrader`](tools/PackageUpgrader/README.md) — HTTP endpoint service for package upgrades

### Messaging, Network & Telemetry Services
- [`pubsub2pubsub`](tools/pubsub2pubsub/README.md) — Config-driven bridge service translating between any `gucefPUBSUB` backends
- [`pubsub2storage`](tools/pubsub2storage/README.md) — Moves messages bidirectionally between pub/sub topics and storage (with REST API)
- [`PubSubStorageTool`](tools/PubSubStorageTool/README.md) — Companion utility for manipulating `pubsubpluginSTORAGE` files
- [`udp2kafka`](tools/udp2kafka/README.md) · [`udp2redis`](tools/udp2redis/README.md) · [`udp2rediscluster`](tools/udp2rediscluster/README.md) — UDP-to-Kafka and UDP-to-Redis ingestion services
- [`UdpTransformer`](tools/UdpTransformer/README.md) · [`UdpViaTcp`](tools/UdpViaTcp/README.md) — In-flight UDP transformation and UDP-over-TCP tunneling services
- [`ServerPortExtender`](tools/ServerPortExtender/README.md) — Reverses inbound/outbound connection initiation to bypass egress-only restrictions
- [`SocketSink`](tools/SocketSink/README.md) — Captures TCP/UDP traffic to disk for analysis
- [`ProcessMetrics`](tools/ProcessMetrics/README.md) · [`msmqMetrics`](tools/msmqMetrics/README.md) · [`redisinfo`](tools/redisinfo/README.md) — Lightweight process, MSMQ, and Redis cluster metrics services
- [`GucefLogServiceApp`](tools/GucefLogServiceApp/README.md), [`GucefLogServiceLib`](tools/GucefLogServiceLib/README.md), [`GucefLogServiceClientPlugin`](tools/GucefLogServiceClientPlugin/README.md), [`GucefLogService_TestApp`](tools/GucefLogService_TestApp/README.md) — Networked log streaming server, client plugin, library, and tests

### Build, Diagnostics & Utilities
- [`ProjectGenerator`](tools/ProjectGenerator/README.md) · [`ProjectGen`](tools/ProjectGen/README.md) · [`gupProjectGeneratorSvc`](tools/gupProjectGeneratorSvc/README.md) — Meta-project generator CLI, core library, and always-on indexing service
- [`CMakeListGenerator`](tools/CMakeListGenerator/README.md) — Standalone `CMakeLists.txt` source-list generator
- [`MemoryLeakFinder`](tools/MemoryLeakFinder/README.md) — Dynamically loaded memory diagnostics and leak-tracking library
- [`Kaitai`](tools/Kaitai/README.md) — Kaitai Struct definitions for Galaxy Unlimited binary formats
- [`FilePusher`](tools/FilePusher/README.md) · [`FileSorter`](tools/FileSorter/README.md) · [`FileDiff`](tools/FileDiff/README.md) — Directory watcher/uploader, metadata file sorter, and block-level file diff/delta tool
- [`DuplicateFileFinder`](tools/DuplicateFileFinder/) · [`FileReplacer`](tools/FileReplacer/) · [`ReferenceUpdater`](tools/ReferenceUpdater/) · [`GLDriver`](tools/GLDriver/) — File deduplication, replacement, reference update, and GL helper utilities
- [`HDFiller`](tools/HDFiller/README.md) — Disk-fill test utility
- [`AncestryDotComBackup`](tools/AncestryDotComBackup/README.md) & [`AncestryDotComBackupLib`](tools/AncestryDotComBackupLib/README.md) — Local family tree backup and GEDCOM export tool
- [`DCSBruteInstaller`](tools/DCSBruteInstaller/README.md) — Hardware-assisted DCS alarm code testing utility (authorized equipment only)

---

## Roadmap & Open Work

- Static plugin registration for monolithic WebAssembly builds
- Config-driven `CodecChain` and message transform engine
- gRPC plugin built on the API registry and data-driven codecs
- Expanded `DataNode` schema support and `StringView` adoption for static string references
- Additional native TLS providers (Windows SChannel, Apple, browser), server-side TLS, and IPv6
- OpenTelemetry exporter integration in `gucefCOM`
- AWS Lambda integration
- Additional CI generator backends (Jenkins, GitLab CI) in `ProjectGen`
- Platform console client recreation
- Ongoing dependency updates, logging/metrics refinement, and expanded Doxygen documentation

---

## License, Contributing & Background

- **License:** [Apache License 2.0](LICENSE.txt)
- **Contributing:** [docs/CONTRIBUTING.md](docs/CONTRIBUTING.md)
- **Name, History & Author:** [docs/ABOUT.md](docs/ABOUT.md)
