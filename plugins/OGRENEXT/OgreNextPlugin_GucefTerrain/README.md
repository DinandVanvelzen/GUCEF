# OgreNextPlugin_GucefTerrain

A plugin of OgreNext that draws the terrains of cooked scenes: the `.gupterrain` definitions that `assetcookerOGRE` and
`assetcookerOGRENEXT` write. It needs no operating system packages of its own. The renderer is an adaptation of the terrain sample of
OGRE-Next, see below.

The plugin registers a factory in `COgreNextTerrainFactories` of `pluginglueOGRENEXT`. `COgreNextSceneBinder` makes the terrains of the
nodes with the user data `terrain` through it; an application can ask the factory itself:

```cpp
CIOgreNextTerrainFactory* factory = COgreNextTerrainFactories::Get();       // NULL without the plugin
CIOgreNextTerrain* terrain = factory->CreateTerrain( sceneManager, definition, resourceGroup, origin, problem );
terrain->Update( camera );                  // every frame, before it is drawn
terrain->GetHeight( x, z, height );         // false outside of the terrain and in holes
terrain->GetProblems();                     // what of the definition is not drawn as it is written
factory->DestroyTerrain( terrain );         // before the scene manager goes
```

## What is drawn

- One grid covers the whole terrain, whatever its number of pages. Its vertices are 1, 2, 4 ... quads apart in rings around the camera. The
  vertex shader reads the heights from a 16 bit texture and moves the vertices between two levels gradually (geomorphing), so there are no
  steps, no cracks and no skirts.
- The normals come from the heights of the whole terrain, so the borders of pages do not show in the light.
- A page has up to 8 layers with the blend kinds of the definition: weight, height, height with a transition, and alpha. A layer has a
  picture of the colour and one of the normal and the height, and optionally one of the surface, or a material graph.
- Against visible repetition the brightness changes slowly over the ground, far ground mixes in the pictures at a larger scale, and
  steep ground gets the pictures from the side as well.
- Holes per quad or per vertex, as in the definition.
- The shadow that the ground throws on itself and on everything else of the scene, with a soft border. A compute shader walks along
  the light over the heights. It is made again when the light or the ground changes, and it applies to all materials of the PBS of GUCEF.
- The surface is an ordinary datablock of the PBS of GUCEF: lights, shadow maps, baked light, fog, decals and the
  features of whole passes work as on other objects.

| Class | Role |
|---|---|
| `COgreNextTerrainFactory`, `COgreNextDefinedTerrain` | makes a terrain of a definition and its files |
| `COgreNextTerrain` | the patches that are drawn; can be used without a definition |
| `CTerrainHeightField` | the heights: bounds, height at a place |
| `CTerrainLevelGrid`, `CTerrainCell` | which patches with which level are drawn for a camera |
| `COgreNextTerrainMaps` | the textures of the heights and the normals |
| `COgreNextTerrainMaterial`, `CTerrainLayer` | the datablock and the values of the layers |
| `COgreNextTerrainGraphs` | the material graphs of layers |
| `COgreNextTerrainShadow` | the shadow of the ground |

The shader pieces are in the data of `pluginglueOGRENEXT`: `Hlms/Gucef/Any/GucefTerrain_piece_all.any`,
`Hlms/Gucef/Any/GucefTerrainShadow_piece_all.any` and `Compute/GucefTerrainShadow_*`.

## Limits

- A page with more than 8 layers is drawn with its first 8. The cooker keeps the 8 with the most weight.
- Graphs of layers use the texture slots of the datablock that are free. A layer whose graph does not fit shows its pictures.
- A pass has the ground shadow of one terrain, the first of the scene.
- The grass and the painted details of a definition are not drawn, and its composite pictures are not used.
- A terrain is not turned and not scaled by its node.
- The heights are in memory as a whole. There is no streaming of pages.

`GetProblems()` names what of a definition is not drawn as written.

## The terrain sample of OGRE-Next

The camera centred levels, the heights that are read in the vertex shader and the shadow of the ground come from `Samples/2.0/Tutorials/Tutorial_Terrain`
of [OGRE-Next](https://github.com/OGRECave/ogre-next), branch v3-0, commit 4c97d03a2c2b94281013d5ba6124dbd7ec375ebd. The changes:

- `HlmsTerra` and its datablock are not used: the pieces are on the PBS of GUCEF, with up to 8 blended layers per page instead of 4 detail maps.
- `Terra` and `TerrainCell`: instances of one patch mesh replace the generated strips, gradual movement between the levels replaces the skirts, and the levels
  snap to the grid with a floor, also at negative coordinates. One object covers all pages.
- `ShadowMapper`: the start of every line of the walk is calculated instead of read from buffers, the result has 16 bits per channel, and
  heights of a `UNORM` texture are not divided a second time.
- Holes, the normals over page borders, large scale variation and the pictures from the side are added.

It is under the MIT license:

> OGRE (www.ogre3d.org) is made available under the MIT License.
>
> Copyright (c) 2000-2021 Torus Knot Software Ltd
>
> Permission is hereby granted, free of charge, to any person obtaining a copy of this software and associated documentation files (the "Software"), to deal
> in the Software without restriction, including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
> copies of the Software, and to permit persons to whom the Software is furnished to do so, subject to the following conditions:
>
> The above copyright notice and this permission notice shall be included in all copies or substantial portions of the Software.
>
> THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
> FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
> IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
