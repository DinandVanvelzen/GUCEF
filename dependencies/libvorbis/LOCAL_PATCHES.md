Local patches of libvorbis in GUCEF
==================================

The vendored libvorbis (1.3.7, the `lib/` sources of libvorbis, libvorbisfile and libvorbisenc with the public headers)
differs from upstream in these places, each marked with a `DV edit` comment. Both are memory leak fixes; no upstream
fix exists after 1.3.7.

1. **Residue allocated twice for surround encoders** (`lib/vorbisenc.c`, `vorbis_encode_residue_setup()`): with 3 to 8
   channels the mapping templates of both block sizes reference the same residue number, so the setup runs twice for one
   slot and the first allocation was overwritten and leaked (about 2.8 KB per encoder initialisation, found with
   AddressSanitizer / LeakSanitizer). The second run frees the earlier allocation of the slot first.
   Marker: `/* DV edit: with 3 to 8 channels the mapping templates of both block`
2. **Leaks on the error paths of chained files** (`lib/vorbisfile.c`, `_bisect_forward_serialno()`): when
   `_fetch_headers()` fails after it allocated the serial number list (damaged chained files), the list is freed;
   when the recursive call fails, the list and the local `vorbis_info` / `vorbis_comment` headers, which are not yet
   owned by the `OggVorbis_File`, are freed as well.
   Markers: `/* DV edit: _fetch_headers can fail after it already allocated the` and
   `/* DV edit: same leak on the failing recursion; the local headers`

Users: `plugins/AUDIO/audiocodecpluginOGG`; `tests/gucefAUDIO_TestApp` (`TestAudioCodecOgg.cpp`) decodes and encodes
Ogg Vorbis through it.
