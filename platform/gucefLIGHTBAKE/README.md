# gucefLIGHTBAKE

Baked lighting: UV atlas generation, path traced lightmaps with shadow masks and denoising, light probes and reflection probes, run on the thread pool.

## Main classes

`CBakeScene`, `CBakeSettings`, `CBakeResult`; `CUvAtlas`; `CPathTracer`, `CLightmapBaker`, `CProbeBaker`, `CReflectionProbeBaker`; `CBakedProbeField`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH, gucefGEOMETRY, gucefIMAGE, xatlas.
- Used by: the test application(s) gucefLIGHTBAKE_TestApp.
