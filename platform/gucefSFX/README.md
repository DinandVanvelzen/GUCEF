# gucefSFX

Engine independent definitions of special effects. "SFX" is the umbrella: a special effect combines visual effects
and audio effects. The module holds the data model, its validation and serialization, the library that loads and
saves it, and the interfaces by which an effect player reaches its host. It does not draw and it does not play.

## Scope

- `CEffectDefinition` (`gucefSFX_CEffectDefinition.h`): a visual effect, a list of layers (`SEffectLayer`) with a
  lifetime and the information a player's budget and level of detail use. Layer kinds (`EEffectLayerKind`): particle,
  beam, trail, ground decal, icon, tint, mesh shell, light and gas. Layers are placed with `EEffectAttach`
  (socket, ground, world) and oriented with `EEffectOrient`. Validates and serializes to a `CDataNode` and to JSON.
- `CEffectLibrary`: the visual effect definitions an application knows, by id. Reads `.gupvfx` files through the
  VFS with the JSON codec; a later definition replaces an earlier one with the same id.
- `CSpecialEffectDefinition` (`.gupsfx`): the umbrella. A list of parts (`SSpecialEffectPart`), each a visual effect
  or an audio effect by id, with a start time and a place. The parts refer to the effects by id; nothing is copied.
- `CFoliageDefinition` (`.gupfoliage`): foliage and grass types, a procedural spawner and the wind of the materials.
- `CInstanceBatchFile` (`.gupinst`): the places of many objects of one mesh, relative to an origin, with their settings.
- `CImpostorDefinition` (`.gupimpostor`), `CImpostorMath`: an impostor and the arithmetic of its atlas of views.
- `CLevelSequenceDefinition` (`.gupseq`): a level sequence, with camera cuts, tracks of properties, events, audio and clips.
- `CIEffectSocketSource`: where the named sockets of a target are in world space, as a position and an orientation.
- `CIEffectGroundProbe`: the height of the ground under a world point.

`SEffectLayer` and `SSpecialEffectPart` are plain aggregates of data with public members, as the definitions are
edited field by field by editors and serializers. The rest of the module is classes with accessors.

## What it is not

- No rendering, no scene graph, no particle simulation and no audio mixing.
- No players. A player consumes these definitions and lives with the engine it plays on (for example the effect
  player of the Ogre glue plugins). The audio effect player is in gucefAUDIO.
- No third party dependency. The module is generic C++ on GUCEF modules, so headless programs can read, validate and
  write effect data without any graphics or audio engine.

## Types of the interfaces

Vectors are `MATH::TFloat32Vector3D` (x, y, z). Orientations are `MATH::TFloat32Quaternion` in the storage order of
gucefMATH: x, y, z, w. An engine whose quaternion order differs, such as w, x, y, z, converts element by element at
the point where it implements or calls an interface.

## Dependencies

gucefMT, gucefCORE, gucefMATH, gucefVFS and gucefAUDIO (`gucefAUDIO_CAudioFxDefinition.h`, the audio effect
definition and its curve and attenuation types used by the audio parts).

## File formats

| Extension | What | Read and written by |
|---|---|---|
| `.gupvfx` | visual effect: layers | `CEffectDefinition`, `CEffectLibrary` |
| `.gupafx` | audio effect | `AUDIO::CAudioFxDefinition` in gucefAUDIO |
| `.gupsfx` | special effect: parts that refer to `.gupvfx` and `.gupafx` ids | `CSpecialEffectDefinition` |
| `.gupfoliage`, `.gupimpostor`, `.gupseq` | foliage types, impostors, level sequences | the class of the same name |
| `.gupinst` | instance batches, binary | `CInstanceBatchFile` |

All but `.gupinst` are stand-alone `CDataNode` documents with a `format` member and a version. The effects are written as JSON; the others
take the codec from the last extension of their name, such as `.gupseq.json`.

## Where related code lives

- Audio effects and their player: gucefAUDIO (`CAudioFxDefinition`, `CAudioFxPlayer`).
- Players of visual and special effects, and the implementations of the two interfaces on scene nodes and bones:
  the Ogre glue plugins (`plugins/SHARED/pluginglueOGRE`, `pluginglueOGRENEXT`) and the animation plugins
  (`plugins/ANIMATION/animpluginOGRE`, `animpluginOGRENEXT`).
- Cooking and editing of effect files: the asset cooker plugin and the asset workbench.
- Tests: `tests/gucefSFX_TestApp`.
