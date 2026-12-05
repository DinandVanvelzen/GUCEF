/*
 *  fontpluginFREETYPE: GUCEF GUI plugin that rasterizes TrueType and OpenType fonts with FreeType
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_FONTPLUGINFREETYPE_CFREETYPEGLYPHOUTLINEFONT_H
#define GUCEF_FONTPLUGINFREETYPE_CFREETYPEGLYPHOUTLINEFONT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#include "gucefVECTORGFX_CGlyphOutlineFont.h"
#define GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H
#endif /* GUCEF_VECTORGFX_CGLYPHOUTLINEFONT_H ? */

#ifndef GUCEF_FONTPLUGINFREETYPE_MACROS_H
#include "fontpluginFREETYPE_macros.h"
#define GUCEF_FONTPLUGINFREETYPE_MACROS_H
#endif /* GUCEF_FONTPLUGINFREETYPE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace FONTPLUGINFREETYPE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A TrueType or OpenType font (the first face of a collection) that gives the outlines of its glyphs, unhinted and unscaled, in ems.
 *
 *  - The font has its own FreeType library and its own copy of the font data, so it lives independent of the extractor that made it.
 *  - Outlines are cached per code point. FreeType is not safe for several threads on one face: every call takes the lock of the font.
 *  - Kerning comes from the 'kern' table of the font. Pair adjustment that the font keeps in OpenType layout tables (GPOS) is not
 *    read: that needs a shaping engine.
 */
class FONTPLUGINFREETYPE_PUBLIC_CPP CFreeTypeGlyphOutlineFont : public VECTORGFX::CGlyphOutlineFont
{
    public:

    /** Reads the font; use IsValid() to see whether that worked */
    explicit CFreeTypeGlyphOutlineFont( const CORE::CDynamicBuffer& fontData );

    virtual ~CFreeTypeGlyphOutlineFont();

    bool IsValid( void ) const;

    virtual VECTORGFX::CGlyphFontMetrics GetMetrics( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HasGlyph( UInt32 codePoint ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetGlyph( UInt32 codePoint, VECTORGFX::CShapePath& outline, Float64& advance ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual Float64 GetKerning( UInt32 leftCodePoint, UInt32 rightCodePoint ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SCachedGlyph
    {
        VECTORGFX::CShapePath outline;
        Float64 advance;
        bool found;
    };

    typedef GUCEF::map< UInt32, SCachedGlyph >  TGlyphCache;

    const SCachedGlyph* Load( UInt32 codePoint ) const;

    private:

    CORE::CDynamicBuffer m_data;
    void* m_library;
    void* m_face;
    Float64 m_unitsPerEm;
    VECTORGFX::CGlyphFontMetrics m_metrics;
    mutable TGlyphCache m_glyphs;
    mutable MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace FONTPLUGINFREETYPE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_FONTPLUGINFREETYPE_CFREETYPEGLYPHOUTLINEFONT_H ? */
