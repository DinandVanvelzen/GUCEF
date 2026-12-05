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
    DRAWINGEFFECT_GLOW          /**< as the shadow, with no offset: a soft halo around the shape */
};
typedef enum EDrawingEffectKind TDrawingEffectKind;

/**
 *  A soft shadow or glow of a shape. 'blur' is the standard deviation of the blur in the units of the drawing and 'strength' multiplies
 *  the blurred coverage (up to full): below 1 it weakens the effect, above 1 it makes it reach further. Written as an 'effect' child of the node of the shape: type (shadow or glow), dx, dy, blur, colour, strength.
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

    bool operator==( const CDrawingEffect& other ) const;

    /** The effect with the values of the parameters, for a shape drawn with a transform that scales by 'scale' */
    bool Resolve( const CDrawingParameters& parameters, Float64 scale, SShadowEffect& effect ) const;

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
