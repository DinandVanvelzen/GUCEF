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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefVECTORGFX_CDrawingEffect.h"
#include "gucefVECTORGFX_DrawingIo.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingEffect::CDrawingEffect( void )
    : kind( DRAWINGEFFECT_SHADOW ) ,
      offsetX()                    ,
      offsetY()                    ,
      blur()                       ,
      colour()                     ,
      strength()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingEffect::~CDrawingEffect()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::operator==( const CDrawingEffect& other ) const
{GUCEF_TRACE;

    return kind == other.kind && offsetX == other.offsetX && offsetY == other.offsetY && blur == other.blur && colour == other.colour && strength == other.strength;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::Resolve( const CDrawingParameters& parameters, Float64 scale, SShadowEffect& effect ) const
{GUCEF_TRACE;

    SRgba8 c( 0, 0, 0, 128 );
    if ( !colour.IsEmpty() && !colour.ResolveColour( parameters, c ) )
        return false;
    const Float64 power = strength.ResolveNumber( parameters, 1.0 );
    effect.colour = c;
    effect.gain = (Float32) ( power < 0.0 ? 0.0 : power );
    const Float64 blurSize = blur.ResolveNumber( parameters, 0.0 );
    effect.blurSigma = (Float32) ( blurSize > 0.0 ? blurSize * scale : 0.0 );
    if ( DRAWINGEFFECT_GLOW == kind )
    {
        effect.offsetX = 0.0;
        effect.offsetY = 0.0;
    }
    else
    {
        effect.offsetX = offsetX.ResolveNumber( parameters, 0.0 ) * scale;
        effect.offsetY = offsetY.ResolveNumber( parameters, 0.0 ) * scale;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::Write( CORE::CDataNode& parent ) const
{GUCEF_TRACE;

    CORE::CDataNode* node = parent.AddChild( "effect" );
    if ( GUCEF_NULL == node )
        return false;
    node->SetAttribute( "type", CORE::CVariant( CORE::CString( DRAWINGEFFECT_GLOW == kind ? "glow" : "shadow" ) ) );
    if ( DRAWINGEFFECT_SHADOW == kind )
    {
        DrawingWriteText( *node, "dx", offsetX.ToString() );
        DrawingWriteText( *node, "dy", offsetY.ToString() );
    }
    DrawingWriteText( *node, "blur", blur.ToString() );
    DrawingWriteText( *node, "colour", colour.ToString() );
    DrawingWriteText( *node, "strength", strength.ToString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::Read( const CORE::CDataNode& node )
{GUCEF_TRACE;

    const CORE::CString type = DrawingReadText( node, "type", "shadow" );
    if ( type != "shadow" && type != "glow" )
        return false;
    kind = type == "glow" ? DRAWINGEFFECT_GLOW : DRAWINGEFFECT_SHADOW;
    offsetX = CDrawingValue( DrawingReadText( node, "dx" ) );
    offsetY = CDrawingValue( DrawingReadText( node, "dy" ) );
    blur = CDrawingValue( DrawingReadText( node, "blur" ) );
    colour = CDrawingValue( DrawingReadText( node, "colour" ) );
    strength = CDrawingValue( DrawingReadText( node, "strength" ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
