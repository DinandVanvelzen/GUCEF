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

#ifndef GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H
#define GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGVALUE_H
#include "gucefVECTORGFX_CDrawingValue.h"
#define GUCEF_VECTORGFX_CDRAWINGVALUE_H
#endif /* GUCEF_VECTORGFX_CDRAWINGVALUE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPAINT_H
#include "gucefVECTORGFX_CDrawingPaint.h"
#define GUCEF_VECTORGFX_CDRAWINGPAINT_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPAINT_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#include "gucefVECTORGFX_CDrawingEffect.h"
#define GUCEF_VECTORGFX_CDRAWINGEFFECT_H
#endif /* GUCEF_VECTORGFX_CDRAWINGEFFECT_H ? */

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
 *  What a style of a drawing sets: any of the fill, the stroke and its width, join, cap, miter limit and dashes, the opacity, the fill
 *  rule and the effects. What is not set stays as it was: applying a style over another changes only what the first sets.
 *
 *  In the DataNode form these are attributes of the node (fill, stroke, stroke-width, join, cap, miter-limit, dashes, dash-offset, opacity,
 *  fill-rule), the children of a gradient paint and an 'effects' child with an 'effect' child for each effect (an 'effects' child without any means no effects).
 */
struct GUCEF_VECTORGFX_PUBLIC_CPP SDrawingStyleSettings
{
    CDrawingPaint fill;
    CDrawingPaint stroke;
    CDrawingValue strokeWidth;
    CDrawingValue miterLimit;
    CDrawingValue dashOffset;
    CDrawingValue opacity;
    Int32 join;                                         /**< a TJoinStyle, or -1 when not set */
    Int32 cap;                                          /**< a TCapStyle, or -1 when not set */
    Int32 fillRule;                                     /**< a TFillRule, or -1 when not set */
    bool hasDashes;
    GUCEF::vector< CDrawingValue > dashes;
    bool hasEffects;
    GUCEF::vector< CDrawingEffect > effects;

    SDrawingStyleSettings( void );

    /** Takes over what 'other' sets */
    void Apply( const SDrawingStyleSettings& other );

    bool operator==( const SDrawingStyleSettings& other ) const;

    bool Write( CORE::CDataNode& node ) const;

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

#endif /* GUCEF_VECTORGFX_SDRAWINGSTYLESETTINGS_H ? */
