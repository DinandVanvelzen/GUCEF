# gucefLIGHTBAKE

Baked lighting: UV atlas generation, path traced lightmaps with shadow masks and denoising, light probes and reflection probes, run on the thread pool.

## Main classes

`CBakeScene`, `CBakeSettings`, `CBakeResult`; `CUvAtlas`, `CUvChartPacker`; `CPathTracer`, `CLightmapBaker`, `CProbeBaker`, `CReflectionProbeBaker`; `CBakedProbeField`.

## Threads

`CBakeParallelRunner` divides the items of a bake over tasks of the thread pool, and the calling thread works on them too. The items are handed out by
`CBakeWorkShare`, which the tasks share: a call from a task of a busy pool completes, because the caller does what no other thread has taken, and a task that
starts after the work is done finds nothing to do. An exception of an item is logged and ends that item only. `Run()` returns the number of items that were
processed, so a caller sees that some are missing.

## Layouts without a bake

`CUvChartPacker` gives triangle meshes a layout in a texture; `CUvAtlas` uses it for lightmaps.

- `LAYOUT_NEW` grows islands from the triangles; `SetHardEdgeAngle()` makes edges above an angle borders of islands. `LAYOUT_PACK_ISLANDS`
  moves the islands of the texture coordinates of one or more meshes to a common texture.
- By default everything goes on one page of exactly the page size, at the largest density that fits; a page that is too small is refused.
  With `SetTexelsPerUnit()` there are as many pages as the density needs.
- Weights per triangle give islands more or fewer texels per unit of length.
- Block aligned islands (`SetIsBlockAligned()`) suit block compressed formats, and pack better on pages of 1024 texels and more: up to 512
  places per side all places for an island are tried, above it a random choice.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH, gucefGEOMETRY, gucefIMAGE, xatlas.
- Used by: the test application(s) gucefLIGHTBAKE_TestApp.
