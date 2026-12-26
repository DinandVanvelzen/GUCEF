# videocodecpluginWEBM

gucefVIDEO codec plugin for WebM and Matroska files: reads VP8 and VP9 video with Opus audio, writes VP9 with Opus.
VP8 is not written: the vendored libvpx holds no VP8 encoder.

## Options of a sink

| Option | Meaning |
|---|---|
| `codec` | `vp9`, the default; any other name is refused |
| `quality` | 0 to 100, 75 by default |
| `videoBitrate` | bits per second. Without `quality` the encoder aims at it; with `quality` it is the most it uses |
| `audioBitrate` | bits per second of a track, 96000 by default |
| `speed` | 0 (best) to 10 (fast), 5 by default |
| `threads` | the logical processors of the machine by default |
| `keyFrameInterval` | frames between key frames at most, 5 seconds by default |

Equal input with equal options gives equal bytes. The number of threads changes the bytes: a caller that needs the same
file on every machine sets `threads`.

## Dependencies and users

- Built as: shared library for linux, mswin, android.
- Depends on: gucefMT, gucefCORE, gucefAUDIO, gucefVIDEO, libvpx, opus, libwebm.
- Loaded at run time through the plugin system by the application that wants it.
