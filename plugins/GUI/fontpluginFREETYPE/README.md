# fontpluginFREETYPE

Font rasterizer and glyph outline extractor "FreeType" for TrueType and OpenType fonts, for gucefGUI and gucefVECTORGFX.

## Main classes

`CFreeTypeFontRasterizer`, `CFreeTypeGlyphOutlineExtractor`, `CFreeTypeGlyphOutlineFont`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefIMAGE, gucefGUI, gucefVECTORGFX, freetype.
- Loaded at run time through the plugin system by the application that wants it.
