Local patches of libparsifal in GUCEF
====================================

The vendored libparsifal (1.1.0, the last release) differs from upstream in these places, each marked with a `DV edit` comment:

1. **Aligned hash table blocks** (`include/libparsifal/xmlhash.h`, `PRVNAM3_SETDT`): the nodes of a hash table come from
   pools as blocks, each with a bucket at its start and a value of the table's type at `dataoffset`. Upstream makes the
   block `dataoffset + sizeof(type)` bytes, so for a type smaller than the alignment of `XMLHTABLEBUCKET` every second
   block starts misaligned for the bucket (the `namedAtts` table of `int` in `parsifal.c` makes blocks of 20 bytes on
   64-bit), which is undefined behaviour on every CPU. The block size is rounded up to the stricter of the alignments of
   the bucket and the type. Upstream has no fix.
   Marker: `/* DV edit: the nodes of a table are taken from pools as blocks of blocksize bytes`

2. **References** (`src/parsifal.c`, `ParseCharRef()` and `ParseEntityRef()`): the number of a character reference is
   refused above U+10FFFF, upstream computes it modulo 2^32 (`&#4294967361;` is read as `A`). In a build without
   `DTD_SUPPORT` a reference to an entity which is not one of the five predefined ones is an error unless
   `XMLFLAG_PRESERVE_GENERAL_ENTITIES` is set, upstream gives it as text. Upstream has no fix.

Known and left as it is, the DStore plugin `dstorepluginPARSIFALXML` deals with each:

- The library is built without `DTD_SUPPORT`, so a document with declarations in its document type declaration is
  refused.
- Without iconv there is no UTF-16, which every XML processor has to read. The plugin hands it over as UTF-8.

Tests: `TestXmlCodecConformance.cpp` of `gucefCORE_TestApp`.

Users: `plugins/CORE/dstorepluginPARSIFALXML`.
