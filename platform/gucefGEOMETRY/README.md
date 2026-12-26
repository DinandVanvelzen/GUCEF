# gucefGEOMETRY

Geometry: 2D and 3D shapes, intersection and distance tests, spatial indexes and grids, ray casting, triangulation, convex hulls, polygon operations, triangle meshes, debug draw lists and transform gizmos.

## Main classes

`CTAxisAlignedBox3D`, `CTSphere`, `CTFrustum`, `CTPolygon2D`; `CTOctree`, `CTDynamicAabbTree`, `CTSpatialHash`, `CTMeshBvh`; `CTRayCaster`; `CTConstrainedDelaunay2D`, `CTQuickHull3D`; `CTGjk`; `CDebugDrawList`; `CTTransformGizmo`.

### Stepped surfaces

Ground made of square cells with four corner heights each, turned into smooth ground with upright walls where the heights of two cells differ.

- `CSteppedSurfaceView`: read-only view over the caller's own cell memory (heights, material, liquid, deck and flags by stride and offset), with a border around the part to be built. Copies nothing. `SetFarHeights` adds coarse heights for occlusion over longer distances.
- `CSteppedSurfaceSettings`: smoothing, relief, wall shape, border skirts and the other limits.
- `CSteppedSurfaceMesher`: builds one square chunk into a `CSteppedSurfaceMesh`, at three levels of detail. `BuildTransition` also gives each vertex its height in an earlier state of the cells. One mesher per task; once its buffers have grown it allocates nothing.
- `CSteppedSurfaceMesh`: separate `CSteppedSurfaceMeshPart`s for ground, walls, liquids and decks. Parts have 32-bit indices; `CanUse16BitIndices` says when they fit in 16 bits.
- `CSteppedSurfaceQuery`: height and ray queries on the triangles of the most detailed level. Keeps a compact copy of the ground triangles for the heights: a mesh that was built again has to be set again.
- `CCellDistanceField`: distance of every cell to the nearest marked cell.

Neighbouring chunks have bit-equal borders at the same level; borders between different levels are closed by skirts. The result depends only on the cells, the settings and the position of the chunk, not on the order of building or the thread.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH.
- Used by: AssetConverter, AssetConverterLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT and 22 more; also test applications such as AssetConverterLib_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
