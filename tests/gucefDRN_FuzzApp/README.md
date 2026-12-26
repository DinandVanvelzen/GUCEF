# gucefDRN_FuzzApp

Fuzz targets for everything gucefDRN reads from received data. One program, one target per parser, chosen by name.
The targets drive real nodes over channels in memory with a time of their own, so no network is used.

## Targets

| Target | What gets the input |
|---|---|
| `wire` | `CDRNWireReader` |
| `packet` | packet header and the framing of the messages in a packet |
| `ackranges` | acknowledgement ranges |
| `link` | packets on an operational link, with and without packet protection: fragments, acknowledgements, ack wait, repeats |
| `handshake` | packets at either end before and during authentication |
| `relay` | relay messages, at the service and at a client |
| `probe` | connectivity probes and the packet of a change of address |
| `records` | the readers of the records of membership, election, votes, lockstep, grid runs and namespaces |
| `documents` | binary variants and documents (`CDataNode`), RPC frames and RPC messages |
| `control` | link control messages after authentication |
| `replicator`, `stream`, `bulk`, `session`, `leader`, `app`, `rpc`, `resource`, `lockstep` | messages of a class, after authentication, in a session of three nodes |

The last nine and `control` are one class, `CFuzzDRNMessageTarget`, with a table of message class and opcode each. A new
message is a line in its table in `src/FuzzDRNTargets.cpp`; a new parser is a class derived from `CFuzzDRNTarget` and a
line in the table of targets there.

## Checks

Besides crashes and what the sanitizers report:

- an input allocates at most 64 MB (`--memory-limit=MB`) in at most 300000 allocations,
- after a hostile input a valid message is still taken: by the node for members that sent nothing, and over the link of
  the sender when that link stayed up,
- what a record or document reader takes can be written and read again.

## With libFuzzer

Needs clang with its libFuzzer and sanitizer runtimes, and a build directory of its own:

```sh
cmake -S <GUCEF> -B <build> -G Ninja -DGUCEF_BUILD_TARGET=GUCEF_exe_gucefDRN_FuzzApp -DBUILD_SHARED_LIBS=ON \
      -DCMAKE_BUILD_TYPE=release -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ \
      -DCMAKE_PROJECT_INCLUDE=<GUCEF>/tests/gucefDRN_FuzzApp/FuzzDRNLibFuzzer.cmake
ninja -C <build>

<build>/bin/gucefDRN_FuzzApp --list
<build>/bin/gucefDRN_FuzzApp --target=session --write-seeds=<seeds>
<build>/bin/gucefDRN_FuzzApp --target=session -max_len=4096 -detect_leaks=0 <corpus> <seeds>
```

Arguments that start with `--` are those of the program, the others those of libFuzzer. Leak detection after every input
slows the targets down several times; run the corpus once with it on at the end.

## Without libFuzzer

A build of the program with any compiler has a `main()` of its own, which runs files and folders of inputs or seeded
changes of them:

```sh
gucefDRN_FuzzApp --target=session --write-seeds=<seeds>
gucefDRN_FuzzApp --target=session <file or folder>...
gucefDRN_FuzzApp --target=session --mutate=100000 --seed=7 --artifact=last.bin <seeds>
```

Without arguments it runs nothing. The same seed over the same folder of inputs gives the same changed inputs.
The first inputs hold random identifiers in some targets (`probe`, `rpc`, `lockstep`), so write them to a folder and
pass it: without files they are made anew by every run. `--artifact` keeps the input that is being run.

## Reproducing

The message targets take a fresh session for every input. `--reuse=N` keeps a session for up to N inputs while nothing
was lost in it, which is many times faster; a failure found that way may need the inputs before it. Encrypted links
use fresh keys, so their bytes differ from run to run while the messages inside are the same. Bulk hashes and resource
reads run on the threads of the task manager.

The codec plugin `codecspluginMONOCYPHER` is needed for encrypted links; without it the `leader` target does not start.
