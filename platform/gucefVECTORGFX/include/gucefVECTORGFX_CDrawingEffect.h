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

#ifndef GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#define GUCEF_VECTORGFX_CDRAWINGEFFECT_H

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

#ifndef GUCEF_VECTORGFX_CBEVELEFFECT_H
#include "gucefVECTORGFX_CBevelEffect.h"
#define GUCEF_VECTORGFX_CBEVELEFFECT_H
#endif /* GUCEF_VECTORGFX_CBEVELEFFECT_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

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


/** What an effect of a drawing does */
enum EDrawingEffectKind
{
    DRAWINGEFFECT_SHADOW = 0 ,  /**< a blurred copy of the shape moved by the offset, below it */
    DRAWINGEFFECT_GLOW       ,  /**< as the shadow, with no offset: a soft halo around the shape */
    DRAWINGEFFECT_INNER_SHADOW, /**< the shadow that the edge of the shape casts into it: drawn over the fill, inside the shape only */
    DRAWINGEFFECT_BEVEL         /**< a lit edge along the inside of the shape: a highlight where it faces the light, a shade where it faces away */
};
typedef enum EDrawingEffectKind TDrawingEffectKind;

/**
 *  A soft shadow or glow of a shape. 'blur' is the standard deviation of the blur in the units of the drawing and 'strength' multiplies
 *  the blurred coverage (up to full): below 1 it weakens the effect, above 1 it makes it reach further. Written as an 'effect' child of the node of the shape: type (shadow or glow), dx, dy, blur, colour, strength.
 *
 *  The effects 'inner-shadow' (dx, dy, blur, colour, strength: here 'strength' multiplies the alpha, up to 1) and 'bevel' (depth, soften, angle in degrees with
 *  135 for light from the top left, highlight, shade, strength) are drawn over the fill of the shape and only inside it; the others go below the shape.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CDrawingEffect
{
    public:

    CDrawingEffect( void );

    ~CDrawingEffect();

    TDrawingEffectKind kind;
    CDrawingValue offsetX;
    CDrawingValue offsetY;
    CDrawingValue blur;
    CDrawingValue colour;
    CDrawingValue strength;
    CDrawingValue depth;                /**< bevel: how far the lit edge reaches into the shape */
    CDrawingValue soften;               /**< bevel: extra softness */
    CDrawingValue angle;                /**< bevel: the direction of the light in degrees, 135 is from the top left */
    CDrawingValue highlight;            /**< bevel: the colour of the edge that faces the light */
    CDrawingValue shade;                /**< bevel: the colour of the edge that faces away */

    /** Whether the effect is drawn over the shape (inner shadow, bevel) and not below it */
    bool IsInner( void ) const;

    /** Whether the effect is a bevel, with the settings of a bevel to resolve with ResolveBevel() */
    bool IsBevel( void ) const;

    bool operator==( const CDrawingEffect& other ) const;

    /** The effect with the values of the parameters, for a shape drawn with a transform that scales by 'scale' */
    bool Resolve( const CDrawingParameters& parameters, Float64 scale, SShadowEffect& effect ) const;

    /** The bevel with the values of the parameters, for a shape drawn with a transform that scales by 'scale'; false when the effect is not a bevel */
    bool ResolveBevel( const CDrawingParameters& parameters, Float64 scale, CBevelEffect& effect ) const;

    /** Adds the effect as a child of the parent */
    bool Write( CORE::CDataNode& parent ) const;

    bool Read( const CORE::CDataNode& node );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CDRAWINGEFFECT_H ? */
