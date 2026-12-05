# guppack reference packs

These files are produced by the reference implementation (the tests of `vfspluginGUPPACK`). They let a reader or a writer
of the format be checked without the reference implementation. All keys in them are published test values and protect nothing.

| File | What it is |
|---|---|
| `vec_p0.guppack` | open pack (profile 0), single file |
| `vec_p1.guppack` | the same entries, signed (profile 1) |
| `vec_p2.guppack` | the same entries, signed, with every block sealed (profile 2) |
| `vec_p3.guppack`, `vec_p3.000.gupvol` to `vec_p3.002.gupvol` | the same entries in the split layout, signed, sealed, with protected sections and hidden names (profile 3) |
| `test_keys.txt` | the signing seed and public key, the content key, the key id, the content domain id, the title id |
| `expected_entries.txt` | the SHA-256, the size and the path of the content of every entry that a reader must find |

Every pack holds these entries, in these ways of storing them:

| Path | Storage |
|---|---|
| `docs/readme.txt` | uncompressed |
| `docs/config.json` | compressed per block (deflate) |
| `docs/stream.json` | compressed as one stream (deflate), cut into blocks for storage |
| `bin/random.dat` | uncompressed, does not compress |
| `small/a.txt`, `small/b.txt`, `small/c.txt` | solid block shared by the three entries |
| `nested/inner.guppack` | a guppack stored as it is (passthrough), 200 bytes of text inside |

How to use them:

* Mount or read each pack as the specification says and compare the content of every entry with `expected_entries.txt`.
  The `nested/inner.guppack` entry is a pack itself, its content is not listed.
* Packs of profile 1 to 3 need a trust policy with the signing public key of `test_keys.txt` for channel 1. Packs of profile 2 and 3
  need the content key for the key id and the content domain id of `test_keys.txt`, generation 1.
* The packs of profile 1 to 3 have generation 1, the pack id is 16 bytes of which the first byte is `a0` to `a3` for the profiles 0 to 3 and the others are zero, and the title id is in `test_keys.txt`.
* The files are the same on every run of the reference implementation. A writer that is given the same inputs, settings and keys
  produces the same bytes, as long as it also produces the same deflate output; the bytes of a compressed entry depend on the deflate
  implementation and its level, which is not part of the format. A reader does not depend on that.

The reference implementation pins the SHA-256 of every file here in its tests, and fails when the files change.

## Delta pack vector

| File | What it is |
|---|---|
| `vec_delta_base.guppack` | a signed pack of three entries, generation 1 |
| `vec_delta_result.guppack` | the next generation: `docs/readme.txt` grown, `data/blob.bin` the same, `old/gone.txt` removed, `new/added.txt` added |
| `vec_delta.guppackdelta` | the delta pack between them (section 14 of the specification), signed, with the signed index of the result |
| `vec_delta_info.txt` | the signing seed and public key of the delta vector (not those of `test_keys.txt`), the pack id, the title id, the size and SHA-256 of the delta, the SHA-256 of the content of the entries of both packs and the instructions that the delta must have |

The two packs and the delta are signed for channel 1; a policy that trusts the public key of `vec_delta_info.txt` reads all three. The
reference implementation pins the SHA-256 of `vec_delta.guppackdelta` in its tests.
