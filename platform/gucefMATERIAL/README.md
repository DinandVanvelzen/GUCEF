# gucefMATERIAL

Materials and lighting data that belong to no engine: converters write them, tests and bakes run them on the CPU, and the support library of
an engine draws them. No third party dependency.

| Class | Role |
|---|---|
| `CMaterialGraph` | the material graph: nodes of one to four floats, parameters, textures, collections, outputs, with the axes and the unit of its source. Reads, writes and checks the file `.gupmatgraph` |
| `CMaterialGraphEvaluator` | the value of an output of a graph at one point of a surface, without a GPU |
| `CMaterialGraphIntrinsics` | noise, dither, colour spaces, black body and the wind in trees on the CPU, as the shaders have them |
| `CMaterialGraphCustomCode` | reads the code of `custom` nodes (declarations, assignments, arithmetic, the functions that are ops) and puts nodes in its place, so the CPU and every compiler run it |
| `CMaterialGraphStagePlan` | what a compiler to shader text needs of a graph, see below |
| `CMaterialParameterCollection` | parameters that many materials share: the file `.gupmpc` |
| `CSubsurfaceProfile` | the scattering of light in skin and wax: the file `.gupsss` |
| `CLtcTable`, `CLtcAreaLight` | light of rectangles with linearly transformed cosines |
| `CLightProfile` | the intensity of a light by direction, relative to its peak: the file `.gupies` |
| `CSceneLookDefinition`, `CLookSettings` | the look of a scene: exposure, grading, fog, sky, clouds, and the volumes that change it. The file `.guplook` |
| `CExposureMath`, `CColourGradingLut` | exposure values, camera exposure and adaptation; tone mapping and grading as a table |
| `CScreenSpaceSettings`, `CVolumetricFogSettings` | the values of the screen space effects and of the froxel fog, taken from a look |
| `CAtmosphereModel`, `CSkyConstants` | the scattering of light in the air with its tables, and the constants of the sky shaders |
| `CCloudNoise`, `CCloudField` | the noise volumes of clouds, and the clouds of a sky at a time |
| `CBakedLightingDefinition`, `CBakedLightingData` | baked light: the pages and bindings of lightmaps, lights and reflection probes (`.gupbake`), the light probes and the places of instances (`.gupprobes`) |
| `CLightProbeSampler`, `CReflectionProbeSelector` | the light of a probe field at a point, and the reflection probes of a point |

The files are written by any codec of the data store of gucefCORE, for example as `stone.gupmatgraph.json`, except `.gupprobes`, which is binary. Files are read and
written through gucefVFS.

## Wind in trees

The op `speedTreeWind` gives the offset of a vertex of a tree in the wind. The model is one of its own, defined in `CMaterialGraphIntrinsics::TreeWind()` with its
formulas and the blocks of settings it takes; the data of other wind models does not fit it. The tests of the evaluator and of both engine lines
compare their results.

## The stage plan

`CMaterialGraphStagePlan::Build()` checks a graph and works out, in terms of no shader language:

- a copy of the graph with the same node ids in which everything that depends on constants only is a constant, and an `if` with constant
  operands is the branch that they choose;
- `GetNodes()`: the nodes that a set of outputs needs, operands first, and what they read from outside of the graph (`ENeed`). A shadow map asks for
  the opacity mask only;
- `GetValues()`: the parameters and collection entries that some output uses, with their places in one block of floats that a shader reads as an
  array of float4;
- `GetTextures()`: the textures that some output uses, first those of the opacity mask.

Equal graphs give equal plans. `CMaterialGraphPieceWriter` of `pluginglueOGRENEXT` writes shaders from it; the compiler of
`pluginglueOGRE` has an analysis of its own.
