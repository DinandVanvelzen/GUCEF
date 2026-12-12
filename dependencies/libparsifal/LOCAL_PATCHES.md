Local patches of libparsifal in GUCEF
====================================

The vendored libparsifal (1.1.0, the last release) differs from upstream in this place, marked with a `DV edit` comment:

1. **Aligned hash table blocks** (`include/libparsifal/xmlhash.h`, `PRVNAM3_SETDT`): the nodes of a hash table come from
   pools as blocks of `dataoffset + sizeof(type)` bytes. For a type smaller than the alignment of `XMLHTABLEBUCKET` every
   second block starts misaligned for the bucket at its start (the `namedAtts` table of `int` in `parsifal.c` makes
   blocks of 20 bytes on 64-bit). On CPUs where alignment matters (`GUCEF_CPU_REQUIRES_ALIGNED_ACCESS` in
   `common/include/gucef_platform.h`) the block size is rounded up to the alignment of a bucket, so every block starts
   aligned; on other CPUs the block size is that of upstream. With `PARSIFAL_CUSTOM_GUCEF_BUILD` the header includes
   `gucef_platform.h`, for which the module depends on `gucefHeaders`. Upstream has no fix.
   Marker: `/* DV edit: the nodes of a table are taken from pools as blocks of dataoffset + sizeof(type) bytes. For a type`

Users: `plugins/CORE/dstorepluginPARSIFALXML`.
