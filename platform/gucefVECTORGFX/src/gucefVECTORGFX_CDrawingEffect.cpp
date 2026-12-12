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

#include <math.h>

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
      strength()                   ,
      depth()                      ,
      soften()                     ,
      angle()                      ,
      highlight()                  ,
      shade()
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

    return kind == other.kind && offsetX == other.offsetX && offsetY == other.offsetY && blur == other.blur && colour == other.colour && strength == other.strength &&
           depth == other.depth && soften == other.soften && angle == other.angle && highlight == other.highlight && shade == other.shade;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::IsInner( void ) const
{GUCEF_TRACE;

    return DRAWINGEFFECT_INNER_SHADOW == kind || DRAWINGEFFECT_BEVEL == kind;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::IsBevel( void ) const
{GUCEF_TRACE;

    return DRAWINGEFFECT_BEVEL == kind;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::ResolveBevel( const CDrawingParameters& parameters, Float64 scale, CBevelEffect& effect ) const
{GUCEF_TRACE;

    if ( DRAWINGEFFECT_BEVEL != kind )
        return false;
    SRgba8 high( 255, 255, 255, 160 ), low( 0, 0, 0, 160 );
    if ( !highlight.IsEmpty() && !highlight.ResolveColour( parameters, high ) )
        return false;
    if ( !shade.IsEmpty() && !shade.ResolveColour( parameters, low ) )
        return false;
    const Float64 size = depth.ResolveNumber( parameters, 2.0 );
    const Float64 soft = soften.ResolveNumber( parameters, 0.0 );
    // the direction towards the light: 135 degrees is the top left, y points down on the target
    const Float64 degrees = angle.ResolveNumber( parameters, 135.0 );
    const Float64 radians = degrees * 3.14159265358979323846 / 180.0;
    const Float64 power = strength.ResolveNumber( parameters, 1.0 );
    effect.SetDepth( ( size > 0.0 ? size : 0.0 ) * scale );
    effect.SetSoften( ( soft > 0.0 ? soft : 0.0 ) * scale );
    effect.SetLightX( cos( radians ) );
    effect.SetLightY( -sin( radians ) );
    effect.SetHighlight( high );
    effect.SetShade( low );
    effect.SetStrength( (Float32) ( power < 0.0 ? 0.0 : ( power > 1.0 ? 1.0 : power ) ) );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingEffect::Resolve( const CDrawingParameters& parameters, Float64 scale, SShadowEffect& effect ) const
{GUCEF_TRACE;

    if ( DRAWINGEFFECT_BEVEL == kind )
        return false;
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
    const char* typeName = "shadow";
    if ( DRAWINGEFFECT_GLOW == kind ) typeName = "glow";
    else if ( DRAWINGEFFECT_INNER_SHADOW == kind ) typeName = "inner-shadow";
    else if ( DRAWINGEFFECT_BEVEL == kind ) typeName = "bevel";
    node->SetAttribute( "type", CORE::CVariant( CORE::CString( typeName ) ) );
    if ( DRAWINGEFFECT_BEVEL == kind )
    {
        DrawingWriteText( *node, "depth", depth.ToString() );
        DrawingWriteText( *node, "soften", soften.ToString() );
        DrawingWriteText( *node, "angle", angle.ToString() );
        DrawingWriteText( *node, "highlight", highlight.ToString() );
        DrawingWriteText( *node, "shade", shade.ToString() );
        DrawingWriteText( *node, "strength", strength.ToString() );
        return true;
    }
    if ( DRAWINGEFFECT_SHADOW == kind || DRAWINGEFFECT_INNER_SHADOW == kind )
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
    if ( type != "shadow" && type != "glow" && type != "inner-shadow" && type != "bevel" )
        return false;
    kind = DRAWINGEFFECT_SHADOW;
    if ( type == "glow" ) kind = DRAWINGEFFECT_GLOW;
    else if ( type == "inner-shadow" ) kind = DRAWINGEFFECT_INNER_SHADOW;
    else if ( type == "bevel" ) kind = DRAWINGEFFECT_BEVEL;
    depth = CDrawingValue( DrawingReadText( node, "depth" ) );
    soften = CDrawingValue( DrawingReadText( node, "soften" ) );
    angle = CDrawingValue( DrawingReadText( node, "angle" ) );
    highlight = CDrawingValue( DrawingReadText( node, "highlight" ) );
    shade = CDrawingValue( DrawingReadText( node, "shade" ) );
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
