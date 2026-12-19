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

2. **MD5 loader bounds** (`code/AssetLib/MD5/MD5Loader.cpp`): `MakeDataUnique()` checks every index of every triangle,
   refuses a triangle without indices and grows the vertex list for the generated duplicates instead of writing past
   its end (heap buffer overflow of `.md5mesh` files); the weight ranges of the vertices and the joint of every weight
   are checked before use; the weights of a bone are written by index and the bone keeps the count written (a vertex
   with a weight sum of 0 corrupted the weight array of the bone); the floats of a joint in an `.md5anim` frame and the
   cuts of an `.md5camera` file are checked. All refusals are `DeadlyImportError`.
   Markers: `// DV edit` at every change.

3. **Zip compressed AMF** (`code/AssetLib/AMF/AMFImporter.cpp`): an AMF file that is a zip archive with one `.amf` XML
   member is read through `ZipArchiveIOSystem` (`FindAmfMembersOfZip()`, `CanRead()`, `ParseFile()`); none or several
   `.amf` members are refused with `DeadlyImportError`.
   Markers: `// DV edit` at the include, the function and both changes.

Users: `OgreCodec_Assimp` and `OgreAssimpConverter` (`dependencies/Ogre`); `tests/OgreTools_TestApp`.
