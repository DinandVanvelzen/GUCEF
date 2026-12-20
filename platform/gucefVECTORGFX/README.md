# gucefVECTORGFX

Vector graphics: paths, strokes, paints and gradients, anti-aliased rasterizing and tessellation, data driven drawings (`.gupvg`), text layout from glyph outlines, procedural fields and shaded sphere maps.

## Main classes

`CCoverageRasterizer`, `CPathRenderer`, `CPaint`; `CDrawing`, `CDrawingRenderer`, `CDrawingLoader`, `CDrawingMeshCache`; `CTextLayout`, `CGlyphOutlineFont`; `CFieldGraph`; the `CSphere...` classes.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefMATH, gucefGEOMETRY, gucefIMAGE, gucefVFS.
- Used by: assetpluginBLEND, fontpluginFREETYPE, gucefGUI; also test applications such as assetpluginBLEND_TestApp, gucefVECTORGFX_TestApp, guidriverImGuiOgre_TestApp.
