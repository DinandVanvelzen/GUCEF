/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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


#ifndef GUCEF_VECTORGFX_STEXTEFFECTS_H
#define GUCEF_VECTORGFX_STEXTEFFECTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What is drawn around and behind the letters of a text, in the units of the layout of the text (the units of STextLayoutOptions::size):
 *
 *  - the fill: the colour of the letters;
 *  - the outline: the glyph outlines stroked 'outlineWidth' wide on the outside (the stroke is twice that wide, centred on the outline,
 *    and drawn below the fill), with round joins so that the corners of letters stay round;
 *  - the shadow: the same text moved by the offset and drawn below the outline. A shadow without blur is a hard copy that takes the
 *    outline with it. A shadow with a blur (the standard deviation, in the same units) is a soft one, made by the drawing effect of
 *    the shape below the text: it follows the shapes of the glyphs, not the band of the outline.
 *
 *  The layers are drawn one over the other, so a translucent fill shows the outline below it through the letters, and a translucent
 *  outline or hard shadow is darker where its fill and its stroke overlap: use opaque colours for those.
 */
struct GUCEF_VECTORGFX_PUBLIC_CPP STextEffects
{
    SRgba8 fillColour;

    bool hasShadow;
    Float64 shadowOffsetX;
    Float64 shadowOffsetY;
    Float64 shadowBlur;
    SRgba8 shadowColour;

    Float64 outlineWidth;           /**< how far the outline reaches outside of the glyphs; 0 for no outline */
    SRgba8 outlineColour;

    STextEffects( void );

    /** Whether there is a shadow or an outline */
    bool HasEffects( void ) const;

    /**
     *  How far the effects reach beyond the glyph outlines on every side (all of them 0 for no effects): what a place that holds the text must
     *  leave free. The shadow counts its offset and three times its blur.
     */
    void GetReach( Float64& left, Float64& top, Float64& right, Float64& bottom ) const;

    /** Adds an exact description of the effects to a key, for a cache that holds anything that depends on them */
    void AppendKey( CORE::CString& key ) const;

    bool operator==( const STextEffects& other ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_STEXTEFFECTS_H ? */
