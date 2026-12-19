# OgreNextPlugin_GucefParticleFX

A plugin of OgreNext with particle affectors and particle system renderers. The cooker `assetcookerOGRENEXT` writes them in the
`.particle` scripts of assets. The emitters come from the ParticleFX plugin of OgreNext. It needs no operating system packages of its own.

The affectors `GucefColourCurve`, `GucefSizeCurve`, `GucefDrag`, `GucefVortex`, `GucefWind` and `GucefOrbit` are the sources of
`OgrePlugin_GucefParticleFX`, compiled for this line; its README describes them. Both plugins load in one process.

| Renderer | Draws |
|---|---|
| `gucef_ribbon` | one strip through the particles in the order of their age |
| `gucef_trail` | a strip behind every particle |
| `gucef_sprite_sheet` | a billboard per particle with a cell of a sprite sheet |

The ribbon and the trail draw with `v1::BillboardChain`, the sprite sheet with `v1::BillboardSet`.

## gucef_sprite_sheet

It has the parameters of the billboard renderer of OgreNext and:

| Parameter | Meaning |
|---|---|
| `stacks`, `slices` | the rows and the columns of the sheet |
| `texcoord_start`, `texcoord_count` | the first cell and the number of cells (0: all from the first one on); cells are numbered row by row from the top left |
| `duration` | the seconds of a pass over the cells; 0: the animation follows the age; -1: the particle keeps its first cell |
| `random_offset` | every particle starts at a random cell |
| `start_phase` | the lowest and the highest start of a particle, in passes over the cells |
| `cycles` | passes per life, with `duration 0` |
| `frame_curve` | groups `t low high`: the position in the cells (0 to 1) over the age (0 to 1); a particle has a curve between the two |
| `random_row` | every particle picks a row; `texcoord_start` and `texcoord_count` count within the row |

The defaults play all cells once over the life. A particle keeps its random values for its life.
