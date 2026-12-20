# OgrePlugin_GucefParticleFX

A plugin of Ogre 1.x with particle affectors and particle system renderers that the ParticleFX plugin of Ogre does not have. The cooker `assetcookerOGRE`
writes them in the `.particle` scripts of assets. It needs no operating system packages of its own.

| Affector | Effect |
|---|---|
| `GucefColourCurve` | colour keys over the age, times a random colour per particle; `hdr_fold` and `hdr_scale` keep colours brighter than 1 |
| `GucefSizeCurve` | size keys over the age, times a random scale per particle |
| `GucefDrag` | drag, constant, over the age or by the square of the speed, and a speed limit |
| `GucefVortex` | acceleration around and away from an axis |
| `GucefWind` | the velocity of a particle approaches that of the wind |
| `GucefOrbit` | rotation around the centre of the system and a speed away from it, over the age |
| `GucefSpriteSheet` | the cell of a sprite sheet that a particle shows |

The parameters are described where they are registered, in `src/OgrePlugin_GucefParticleFX_CParticleAffectors.cpp`.

## GucefSpriteSheet

The system names its cells with `texture_sheet_size`. The affector `TextureAnimator` of Ogre plays them at a constant pace;
`GucefSpriteSheet` adds a curve of the frame, passes per life, a range of start frames and a row per particle.

| Parameter | Meaning |
|---|---|
| `sheet` | the rows and the columns of the sheet |
| `texcoord_start`, `texcoord_count` | the first cell and the number of cells (0: all from the first one on); cells are numbered row by row from the top left |
| `duration` | the seconds of a pass over the cells; 0: the animation follows the age; -1: the particle keeps its first cell |
| `random_offset` | every particle starts at a random cell |
| `start_phase` | the lowest and the highest start of a particle, in passes over the cells |
| `cycles` | passes per life, with `duration 0` |
| `frame_curve` | groups `t low high`: the position in the cells (0 to 1) over the age (0 to 1); a particle has a curve between the two |
| `random_row` | every particle picks a row; `texcoord_start` and `texcoord_count` count within the row |

`CSpriteSheetAnimation` has the choice of the cell and `CTSpriteSheetParameters` its parameters. A particle keeps its random
values for its life.

## Renderers

`gucef_ribbon` draws one strip through the particles in the order of their age, `gucef_trail` a strip behind every particle, `gucef_mesh` a mesh per particle.

| Parameter of `gucef_mesh` | Meaning |
|---|---|
| `mesh` | `file [weight] [scale x y z] [rotation w x y z] [pivot x y z]`; one line per mesh, of which a particle gets one by weight |
| `reference_size` | twice the largest distance from the origin of a mesh; the width of a particle is this times its size |
| `material_override`, `material_override_per_submesh` | the material of every submesh, or one per submesh (`-` keeps that of the mesh) |
| `facing`, `facing_axis`, `up_axis`, `locked_axis` | `default`, `velocity`, `camera_position` or `camera_plane`; the axes of the mesh that follow, and the axis that stays (`x y z local` or `world`) |
| `scale_min`, `scale_max`, `scale_uniform` | the random scale per axis |
| `start_rotation_min`, `start_rotation_max`, `rotation_rate_min`, `rotation_rate_max`, `rotation_order` | the random rotation at the start in degrees, and per second |
| `sub_uv`, `sub_uv_frames_per_life`, `sub_uv_start`, `sub_uv_frame_count` | `columns rows [blend]` of a sheet and the frames that a particle shows |
| `sort` | `none`, `view_depth`, `age_ascending` or `age_descending` |
| `min_camera_distance`, `max_camera_distance`, `lod_level` | the distances between which particles are drawn, and the level of the meshes |

## Relation to the other modules

`OgreNextPlugin_GucefParticleFX` compiles `CParticleAffectors`, `CSpriteSheetAnimation`, `CParticleTrails` and `CMeshParticleTransform` of this module for OgreNext. Code in them compiles
with both lines; the namespace comes from `OgrePlugin_GucefParticleFX_ogreline.h`. `CSpriteSheetAffector` is for Ogre 1.x only: the
particles of OgreNext have no cell, its renderer `gucef_sprite_sheet` chooses it.
