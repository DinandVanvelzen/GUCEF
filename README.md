# GUCEF

This is the main mono-repo for the Galaxy Unlimited Platform.
The software contained herein is a collection of libraries and derived services and applications all fairly generic in nature.
The overarching purpose of these libraries is to act as a C++ toolchest with which to rapidly develop applications and services.
Some such tools/applications/services are included in the same mono-repo as well.

Note that the main platform modules intentionally do not mandate newer versions of C++ to allow them to be used in situations where no modern compiler is available. 
Any use of newer language features tends to be handled via macros for that reason such that the code can still compile using older compilers.

## About the name
GUCEF stood for "Galaxy Unlimited Client Engine Framework" at one time. It was part of a multi-tier stack that had independent GUCE and GU software stack tiers.
GUCE stood for "Galaxy Unlimited Client Engine".
GUC stood for "Galaxy Unlimited Client".
GU is still the abbreviation for "Galaxy Unlimited".
At this time GUCEF and GUCE have merged together and some parts of GUC and GU have been incorporated as well.
Instead of being client-side focused at lot of the new development has focused on supporting services and generally back end development.
At this time the generic code in this repo is often refered to as the Galaxy Unlimited Platform (GUP).

## A bit of history
Throughout the years various codebases were created and lessons learned  by the author. Slowly but surely a common core of code emerged that started growing organically.
The original common core code base was partially lost a couple times due to data rentention issues and youngster backup practices, further constrained by a lack of financial resources.
Various repositories were merged together, combining various partial backups to create the first version of the GUCEF repo. This first version found its public home on SourceForce.
Originally CVS was used as the version control system, followed by SVN and later followed by Git. When the move to Git was contemplated a new home for the open source repo was also considered.
Due to growing open-source community popularity GitHub won the day as the new home for GUCEF and some related repos where it remains today.

## About the author
Aside from the dependencies almost all code in this repository was written by Dinand Vanvelzen. 
Dinand started programming as a child during the 1980s, writing assembly code for the MSX which was a Philips designed take on a PC concept.
Later on during the 1990s RAD programming principles became the new love afair via Borland Delphi followed by Borland C++ Builder.
At this juncture the author had embarked upon professsional education in the dark arts of software engineering. 
A dual strategy was persued between application programming and back-end/lower-level programming which were distinct degrees at the time.
During this time the codebase you find in this repository continued to grow and evolve as concepts blended and evolved.
During the 2000s the author's main focus was on visualization, mostly 3D graphics both professsionally and as an intellectual curiosity making its way into this repository.
Migration to the United States and starting a family slowed new development to a trickle for a good number of years before beginning to pick back up once the personal situation stabilized.
It is during this phase that youthful idealism started to give way to pragmatism. Professionally the interventional heathcare domain gave way to enterprise healthcare which in turn later gave way to the financial sector.
Subsequent new development has pragmatically focused on common needs in the author's professional life with the incidental oddball projects mixed in as a means to an end.

## mono-repo breakdown
- /platform : this has the main platform modules having both concrete portable functionality and interfaces for utilizing additional functionality via plugins
- /plugins : this has various plugins that can optionally be used to extend platform capabilities
- /projects : this has scripts and the like for generating build projects
- /common/bin : this has binary output of projects
- /dependencies : As the name suggests this folder has the various dependency libraries used by plugins, never by platform libraries directly.
- /tests : As the name suggests, this hold some dedicated test code

## How to generate a project for my IDE
The main method through which IDE project/solution files are supported is via CMake. 
The CMake files themselves are almost all auto-generated via a tool included in this repo called 'ProjectGenerator'.
ProjectGenerator performs an analysis of the files in the repo with minimal ModuleInfo.xml files to identify modules, from there it derives all needed paths and generates the needed files.
This same tool can output middleware files for other toolchains as well, not just CMake. 
There are also premake 4 and premake 5 and android make files included but they are not updated as frequently at the moment so your milage will vary on those.

In most cases you want to go to /projects/CMake first to generate the relevant IDE files.
In that folder you will see various scripts with long names. At some point this will be refactored per the TODO list but for now the scheme is as follows:

As an example you have a script file like 'RunCMake_Shared_CodeBlocks_Unix_Debug_pubsub2pubsub.sh' 
- RunCMake_ : This first segment is just to set it apart from other files in the folder for historical reasons, ignore.
- Shared_ : This segment is mostly related to CMake where the default module build method passed will be 'dynamic' (dll/so) vs static (.lib/.a)
- CodeBlocks_ : This segment has the name of the IDE for which you wish to generate project files, in this example the Code Blocks IDE
- Unix_ : This segment denotes the target platform. Some IDEs support multiple target platforms.
- Debug_ : This segment may not be present for all scripts, it depends on the capabilities of the generator. For some generators the project files themselves need to be created from the start for either debug or release builds. This is not needed in the case of say Visual Studio
- pubsub2pubsub.sh : This segment denotes the main target of the logical view on the entire mono-repo. In this case the service pubsub2pubsub.

In other words the format is:
'RunCMake_Shared/Static_IDE to use_OS Target_Debug/Release_Target name.Executable script extension' 

On Windows when you run the above script and similar it will also trigger a run of the ProjectGenerator.
This is merely intended to make the flow more fool-proof since usually the commited CMake files are already up-to-date and thus this step can usually be x-ed out and skipped.
Following this potential step CMake is invoked to take care of the generation of the build files.
Such files are writting to  /common/bin. This repo follows the thinking that temporary output files should not be co-mingled with code.
If you get into trouble for whatever reason with stale/bad output files (disk issue?) one can always just delete the entire folder structure under /common/bin

## Contained Platform Libraries
- gucefMT: Library with multithreaded programming primitives. Will likely be folded into gucefCORE at some point.
- gucefCORE: Library with functionality that is core to the way functionality build on the platform operates such as the plugin/logging/metrics/eventing/etc systems
- gucefIMAGE: Optional library used when building software that utilizes digital images
- gucefVFS: Optional library used when building software that performs more complex file system style I/O beyond just basic access. VFS = Virtual File System.
- gucefCOMCORE: Optional library used when building software that performs basic networking: sockets, discovery and a TLS client layer with pluggable providers
- gucefCOM: Optional library used when building software that performs networking and uses fairly industry standard functionality such as StatsD, service discovery (mDNS, SSDP), round trip probes, port mapping, STUN, IRC and mail (a MIME mail model, SMTP, POP3 and IMAP clients with STARTTLS and OAuth2 capable authentication)
- gucefWEB: Optional library used when building software that performs Internet/Web style networking: HTTP and HTTPS client and server, WebSockets and JSON-RPC
- gucefPUBSUB: Optional library used when building software that uses publish/subscribe concepts
- gucefGUI: Optional library used when a GUI is needed. Main focus is on GUIs within the context of rendering not OS native GUIs: widgets, themes, forms, windows and scroll panels on top of window and render drivers
- gucefGAMEGUI: Optional library with prebaked GUI forms for rapid game development such as server browser, lobby, chat, player profile and turn wait forms, bound to the gucefMULTIPLAY interfaces
- gucefAUDIO: Optional library used when audio playback, mixing and decoding is needed. Drivers and codecs come as plugins
- gucefVIDEO: Optional library used when video decoding and playback is needed. Codecs come as plugins
- gucefINPUT: Optional library used when support for human input devices is needed.
- gucefAUTH: Optional library used when players, tools or services need to log in with an external identity provider (OAuth2 / OpenID Connect, OpenID 2.0, platform SDKs via plugins) and link several accounts to one identity
- gucefAUTHGUI: Optional library with the user interface for logging in with external identities and the account page of settings, on top of gucefGUI
- gucefDRN: Optional library used when building networked applications on data replication: sessions over pluggable channels with encrypted, authenticated links
- gucefSMDRN: Optional library with sector managed DRN
- gucefMULTIPLAY: Optional library used when building multiplayer: game listings, lobbies, chat, ping, player identity and bans over DRN, with lobby services chosen by name and a lobby server, and matches in progress for turn-based play over any carrier: signed turns and decisions, a match book with your turn notifications, and providers chosen by name
- gucefPRODMAN: Optional library for product management
- gucefLOADER: Optional library used when dynamically loading multiple GUCEF platform versions dynamically 
- gucefPATCHER: Optional library used when support is needed for auto-patching functionality vs an end-user manually downloading updates
- gucefMATH: Optional library used when performing math calculations via OO concepts
- gucefKAITAI: Optional library used when interpretating binary formats leveraging the Kaitai schema to do so

## Contained Platform Plugins
- dstorepluginPARSIFALXML: gucefCORE plugin: Adds DStore (DataNode) codec support for XML. Writing via GUCEF code and reading via the ParsifalXML dependency library
- dstorepluginJSONPARSER: gucefCORE plugin: Adds DStore (DataNode) codec support for JSON. Uses the json-parser and json-builder dependency libraries
- dstorepluginYAML: gucefCORE plugin: Adds DStore (DataNode) codec support for YAML. Uses the libyaml dependency library
- codecspluginZLIB: gucefCORE plugin: Adds codec support for zlib/gzip/deflate/crc32/adler32
- codecspluginMONOCYPHER: gucefCORE plugin: Adds codec support for authenticated encryption, key agreement, signatures, hashing and key derivation using the Monocypher dependency library. Works on every platform
- codecspluginOPENSSL: gucefCORE plugin: Adds the same kind of crypto codecs using the OpenSSL libcrypto of the system
- dstorepluginPROTOBUF: gucefCORE plugin: Adds DStore (DataNode) codec support for protobuf using libprotobuf
- codecspluginSTBRUMMEHASH: gucefCORE plugin: Adds codec support for CRC32/MD5/SHA1/SHA3/SHA256/Keccak
- imgpluginDEVIL: gucefIMAGE plugin: Adds digital image management functionality sourced from the DEVIL image dependency library. Supports various image codecs.
- imgpluginFLIC: gucefIMAGE plugin: Adds image codec support for the FLIC format
- imgpluginFreeImage: gucefIMAGE plugin: Adds digital image management functionality sourced from the FreeImage image dependency library. Supports various image codecs.
- imgpluginITV: gucefIMAGE plugin: Adds image codec support for the ITV image format
- imgupscalepluginNCNN: gucefIMAGE plugin: Upscales pictures with Real-ESRGAN neural networks running on ncnn
- audiocodecpluginAU: gucefAUDIO plugin: Adds codec support for Sun/NeXT .au audio
- audiodriverALSA: gucefAUDIO plugin: Audio driver for ALSA on Linux
- audiodriverWASAPI: gucefAUDIO plugin: Audio driver for WASAPI on Windows
- audiodriverAAUDIO: gucefAUDIO plugin: Audio driver for AAudio on Android
- audiodriverWEBAUDIO: gucefAUDIO plugin: Audio driver for the Web Audio API in browsers (Emscripten)
- videocodecpluginSMK: gucefVIDEO plugin: Adds codec support for Smacker video
- videocodecpluginWEBM: gucefVIDEO plugin: Adds codec support for WebM video (VP8 / VP9 with Opus)
- vfspluginAWSS3: gucefVFS plugin: Adds VFS backend for mounting and using AWS S3 as part of the virtual filesystem
- vfspluginCUEBIN: gucefVFS plugin: VFS backend for CD images described by a CUE sheet (BIN/CUE)
- vfspluginISO9660: gucefVFS plugin: VFS backend for ISO 9660 disc images
- vfspluginLIBARCHIVE: gucefVFS plugin: VFS backend for archives handled by libarchive
- vfspluginGUPPACK: gucefVFS plugin: VFS backend and writer for the guppack asset package format (fast block based reads, optional compression, signing and encryption, split volumes and patch packs)
- vfspluginITV: gucefVFS plugin: VFS backend for mounting and using ITV archive files as part of the virtual filesystem
- vfspluginVP: gucefVFS plugin: VFS backend for mounting and using 'Violation Pack' archive files as part of the virtual filesystem such as used by the games Decent and FreeSpace
- vfspluginZIP: gucefVFS plugin: VFS backend for mounting and using zlib compatible archive files as part of the virtual filesystem such as .gz and .zip
- inputdriverDIRECTINPUT8: gucefINPUT plugin: Adds an input driver for input device interaction via Microsoft DirectInput 8
- inputdriverMSWINMSG: gucefINPUT plugin: Adds an input driver for input device interaction via Microsoft Windows Win32 API messages
- inputdriverANDROID: gucefINPUT plugin: Adds an input driver for touch, mouse and keyboard input on Android, fed by gucefANDROIDGLUE
- inputdriverOIS: gucefINPUT plugin: Adds an input driver for input device interaction via the OIS dependency library
- inputdriverWAYLAND: gucefINPUT plugin: Adds an input driver for the pointer and keyboard of a Wayland seat, for the windows of guidriverWAYLAND
- inputdriverEMSCRIPTEN: gucefINPUT plugin: Adds an input driver for web browsers: mouse, wheel, keys and text of a page
- inputdriverXWINMSG: gucefINPUT plugin: Adds an input driver for input device interaction via the X-Windowing messaging system for Linux
- guidriverNull: gucefGUI plugin: GUI driver that keeps the widgets but draws nothing, for tests and tools
- guidriverEGL: gucefGUI plugin: Window driver giving offscreen OpenGL windows through EGL, for tests, tools and headless runs
- guidriverXWinGL: gucefGUI plugin: Window driver with OpenGL for X11
- guidriverWAYLAND: gucefGUI plugin: Window driver for Wayland: native windows with OpenGL through EGL
- guidriverWin32, guidriverWin32GL, guidriverWin32D3D9: gucefGUI plugins: Window drivers for Windows, plain, with OpenGL and with Direct3D 9
- guidriverAndroidGLES: gucefGUI plugin: Window driver for Android with GLES
- guidriverEmscripten: gucefGUI plugin: Window driver for web browsers: a canvas with WebGL 2
- guidriverRmlUI, guidriverRmlUIOpenGL: gucefGUI plugins: GUI backend using RmlUi, drawing with OpenGL 3.3, OpenGL ES 3 or WebGL 2
- guidriverCEGUI, guidriverMyGUI, guidriverOgre and their OpenGL and Ogre variants: gucefGUI plugins: Glue modules for the CEGUI, MyGUI and Ogre GUI backends
- fontpluginFREETYPE: gucefGUI plugin: Rasterizes TrueType and OpenType fonts with FreeType
- httpclientpluginCURL: gucefWEB plugin: Adds a HTTP client backend using libcurl
- authpluginSTEAM: gucefAUTH plugin: Logging in with the Steam client and Steam OpenID
- authpluginEOS: gucefAUTH plugin: Logging in with Epic Online Services
- authpluginANDROID: gucefAUTH plugin: Logging in on Android devices (Play Games, Credential Manager, Login with Amazon, Custom Tabs)
- prodmanpluginSTEAM: gucefPRODMAN plugin: The store integration of Steam: the installs Steam owns, how its games are started and the page of the Steam store of a product
- prodmanpluginEPIC: gucefPRODMAN plugin: The store integration of the Epic Games launcher: the installs the launcher owns, how its games are started, the exchange-code arguments passed on and the page of the Epic store of a product
- lobbyservicepluginEOS: gucefMULTIPLAY plugin: Lobby service for lobbies on Epic Online Services
- drnchannelpluginEOSP2P: gucefDRN plugin: Channel that moves DRN packets over the Epic Online Services P2P interface
- pluginglueAWSSDK, pluginglueEOS, pluginglueEPIC, pluginglueSTEAM, pluginglueWAYLAND: Shared libraries that own what several plugins share: the AWS SDK, the Epic Online Services platform, the detection of the Epic Games launcher and its games, the detection of the Steam client and its games, and the connection to the Wayland compositor
- pubsubpluginFIX: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for the FIX protocol
- pubsubpluginTEST: gucefPUBSUB plugin: Adds integration and system tests
- pubsubpluginAWSSNS: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for AWS's SNS service. Uses the AWS C++ SDK.
- pubsubpluginAWSSQS: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for AWS's SQS service. Uses the AWS C++ SDK.
- pubsubpluginKAFKA: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for Kafka streams. Uses the RdKafka dependency library.
- pubsubpluginMSMQ: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for MSMQ. Uses the Windows Operating system MSMQ subsystem which needs to be installed.
- pubsubpluginREDISCLUSTER: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for Redis streams. Uses redis++ and hiredis dependencies.
- pubsubpluginSTORAGE: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend that allows easy interaction with the VFS and its capabilities
- pubsubpluginUDP: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for UDP pub/sub via unicast or multicast
- pubsubpluginWEB: gucefPUBSUB plugin: Adds a pub-sub concept compatible backend for Web concepts like HTTP/REST/WebSockets
- ProjectGenDependsFilter: ProjectGen plugin: Allows filtering of libraries in a repo based on a depends.exe tool output report
- ProjectGenVSImporter: ProjectGen plugin: Imports Visual Studio project files to generate a ModuleInfo.xml starting point for a new repo
- comcorepluginDBL: gucefCOMCORE plugin which attempts to provide information from the Myricom DBL network driver
- comcorepluginUPNP: gucefCOMCORE plugin: Port mapping with UPnP IGD through miniupnpc
- comcorepluginGEOOSM: gucefCOMCORE plugin which adds Open Street Maps based geo location lookup capabilities

## Contained Services
- UdpViaTCP: Bridge service which funnels UDP traffic over a TCP segment. Will be superseded by pubsub2pubsub.
- udp2kafka: Adapter service which allows ingress of UDP traffic into Kafka streams. Will be superseded by pubsub2pubsub.
- udp2redis: Adapter service which allows ingress of UDP traffic into Redis streams for non-clustered redis. Will be superseded by pubsub2pubsub.
- udp2rediscluster: Adapter service which allows ingress of UDP traffic into Redis streams for clustered redis. Will be superseded by pubsub2pubsub.
- ProcessMetrics: Agent service which obtains metrics for a target process. Intended as targeted light-weight alternative to high-frequency performance counters and the like
- redisinfo: Monitoring service which uses the Redis protocol to obtain information about Redis clusters and exposes such information as metrics to broadcast
- pubsub2storage: Adapter service which translates more generally between messaging paradigms and storage. Will be superseded by pubsub2pubsub.
- pubsub2pubsub: Adapter service which translates more generally between different messaging paradigms. Will supersede many of the other adapter services.
- FilePusher: Agent service which monitors the file system for certain files and pushes them to a VFS destination for example AWS S3.
- FileSorter: Agent service which automatically sorts files. Handy for initial sort for digital picture and video archive for example.
- GucefLogService: Service which can accept GUCEF platform logs streamed via network connection. Aimed at situations where we cannot have/access local logs
- ServerPortExtender: Service used to reverse inbound/outbound connection initiation for an application server port thus bypassing egress only restrictions
- UdpTransformer: Service which takes ingress UDP and performs a simplistic transform followed by a retransmission
- MsmqMetrics: Agent service which gathers information on MSMQ queues and subsequently gathers and transmits metrics for said queues

## Contained Applications
- gucefLOBBYSERVER: Standalone lobby server for gucefMULTIPLAY, the same server that can be embedded in a game
- gucefPRODMANAPP: Product management application built on gucefPRODMAN

## Contained Tools
- ProjectGenerator: Tool to auto generate various project/module files and different logical views of the same mono-repo
- DCSBruteInstaller: Tool to leverage a combo of some hardware and this software to brute force crack the codes in a DCS home alarm panel
- AncestryDotComBackup: Tool for a lossless backup of an Ancestry.com family tree
- itvExporter: export tool for assets in the ITV data formats
- GucefArchiver: Basic archiver tool that leverages the VFS and its plugins
- HDFiller: As the name suggests, it fills your hard drive. Intended for test scenarios.
- PubSubStorageTool: Tool to manipulate storage files produced by the pubsub storage plugin

## Contained Misc Libraries
- MemoryLeakFinder: Dynamically loaded platform helper library to track down memory leaks aided by GUCEF platform functionality
- ProjectGen: Library that holds all the logic of the ProjectGenerator tool. Its supports plugins to expand functionality.

## TODO list
- IN PROGRESS: Performance improvements for ProjectGenerator
- IN PROGRESS: Add web assembly support via emscripten
- IN PROGRESS: Add support for 'static' plugins (needed for monolithic WASM builds)

- Short term: Complete initial pass at pubsub2pubsub 'web' plugin
- Short term: Complete initial pass at pubsub2pubsub 'aws sns' plugin
- Short term: Complete initial pass at pubsub2pubsub 'aws sqs' plugin
- Short term: Add config driven CodecChain class
- Mid term: Add gRPC plugin based on API registry and data driven codecs
- Mid term: Add JSON RPC plugin based on API registry and data driven codecs
- Mid term: Fix the GitHub CI integration. The auto build trigger link is broken.
- Mid term: Add DataNode schema system
- Mid term: Add config driven message transform engine
- Mid term: Add AWS Lambda support
- Mid term: Use StringView instead of String for all static string references
- Mid term: Turn ProjectGenerator into something that can run as a background service
- Mid term: Complete GitHub Actions support via ProjectGenerator
- Mid term: Add GitLab CI support via ProjectGenerator
- Mid term: Complete renaming platform source files to all have module prefix
- Mid term: Remove dead code as part of a larger revitalization effort of projects contained within the mono-repo. Determine which other apps contained herein is worth saving.
- Mid term: Recreate the platform console client functionality
- Mid term: Complete native secure socket support: a TLS client layer with an OpenSSL provider exists, still needed are the Windows (SChannel), Android and Apple providers, the server side, a browser backend and IPv6
- Mid term: Add OTEL support to gucefCOM
- Long term: rename gucefCOM to gucefCOMM
- Long term: Add Jenkins CI support via ProjectGen's CI Helper backend
- One day: Deprecate/undo the classic MFC style 'C' prefix for classes. This would be a huge change breaking everything which is why it has not occured yet. 
- Ongoing: Evaluate need to update various dependencies considering plethora of constraints
- Ongoing: Refine logging/metrics
- Ongoing: Add more javadoc format (doxygen compatible) documentation
