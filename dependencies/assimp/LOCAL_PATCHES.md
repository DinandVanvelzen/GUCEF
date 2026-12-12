Local patches of Assimp in GUCEF
===============================

The vendored Assimp (6.0.5, import only, configured as OGRE 14.6.3 configures it) differs from upstream in this place,
marked with `DV edit` comments. The hand written `include/assimp/config.h`, `include/assimp/revision.h` and
`include/ModuleInfo.xml` are added files marked `DV added`; they and the left out importers and exporters are described
in `dependencies/README.txt`.

1. **Zero facet normals of STL files** (`code/AssetLib/STL/STLLoader.cpp`): a facet whose stored normal is zero (or not
   a number) gets the normal of its vertices, computed from their order by the added `RepairFacetNormal()`; a degenerate
   facet keeps its normal. It is called for every facet of ASCII files (after the normals are read) and of binary files
   (after each facet is read). STL writers may leave the normal zero for the reader to compute; upstream copies it as it
   is, which draws the facet black (upstream leaves the repair to the `FindInvalidData` post processing step, which the
   Fast preset of the Ogre loader does not run).
   Markers: `// DV edit: the normal of a facet whose stored normal is zero (or not a number), from the order of its vertices. STL writers`
   at the function, and `// DV edit` at both calls.

Users: `OgreCodec_Assimp` and `OgreAssimpConverter` (`dependencies/Ogre`); `tests/OgreTools_TestApp`.
