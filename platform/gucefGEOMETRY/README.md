# gucefGEOMETRY

Geometry: 2D and 3D shapes, intersection and distance tests, spatial indexes and grids, ray casting, triangulation, convex hulls, polygon operations, triangle meshes, debug draw lists and transform gizmos.

## Main classes

`CTAxisAlignedBox3D`, `CTSphere`, `CTFrustum`, `CTPolygon2D`; `CTOctree`, `CTDynamicAabbTree`, `CTSpatialHash`, `CTMeshBvh`; `CTRayCaster`; `CTConstrainedDelaunay2D`, `CTQuickHull3D`; `CTGjk`; `CDebugDrawList`; `CTTransformGizmo`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH.
- Used by: AssetConverter, AssetConverterLib, AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT and 22 more; also test applications such as AssetConverterLib_TestApp, AssetStoreConverterHook_TestApp, AssetWorkbenchStageOGRENEXT_TestApp.
