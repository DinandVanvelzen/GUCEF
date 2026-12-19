/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CRoundedBoxDrawing.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The radius of a corner as an expression: the parameter, at most half of the shortest side, less the inset of the outline */
CString
RadiusExpression( const char* parameter, const char* inset )
{
    CString expression = "max(0,min($";
    expression += parameter;
    expression += ",min($width,$height)/2)-";
    expression += inset;
    expression += ")";
    return expression;
}

/** The outline of the box as path data with expressions: a rounded rectangle whose sides are 'inset' inside the box */
CString
MakePathData( const char* inset )
{
    const CString tl = "{" + RadiusExpression( "rtl", inset ) + "}";
    const CString tr = "{" + RadiusExpression( "rtr", inset ) + "}";
    const CString br = "{" + RadiusExpression( "rbr", inset ) + "}";
    const CString bl = "{" + RadiusExpression( "rbl", inset ) + "}";
    const CString left = CString( "{" ) + inset + "}";
    const CString top = left;
    const CString right = CString( "{$width-" ) + inset + "}";
    const CString bottom = CString( "{$height-" ) + inset + "}";
    const CString radiusTl = RadiusExpression( "rtl", inset );
    const CString radiusTr = RadiusExpression( "rtr", inset );
    const CString radiusBr = RadiusExpression( "rbr", inset );
    const CString radiusBl = RadiusExpression( "rbl", inset );

    // a point that is the edge plus or minus a radius is one expression of its own: the path data syntax holds one number per braces
    CString data;
    data += "M {" + CString( inset ) + "+" + radiusTl + "} " + top;
    data += " L {$width-" + CString( inset ) + "-" + radiusTr + "} " + top;
    data += " A " + tr + " " + tr + " 0 0 1 " + right + " {" + CString( inset ) + "+" + radiusTr + "}";
    data += " L " + right + " {$height-" + CString( inset ) + "-" + radiusBr + "}";
    data += " A " + br + " " + br + " 0 0 1 {$width-" + CString( inset ) + "-" + radiusBr + "} " + bottom;
    data += " L {" + CString( inset ) + "+" + radiusBl + "} " + bottom;
    data += " A " + bl + " " + bl + " 0 0 1 " + left + " {$height-" + CString( inset ) + "-" + radiusBl + "}";
    data += " L " + left + " {" + CString( inset ) + "+" + radiusTl + "}";
    data += " A " + tl + " " + tl + " 0 0 1 {" + CString( inset ) + "+" + radiusTl + "} " + top;
    data += " Z";
    return data;
}

CString
ColourText( const CColour& colour )
{
    return VECTORGFX::CDrawingValue::FormatColour( VECTORGFX::SRgba8( colour.r, colour.g, colour.b, colour.a ) );
}

Int32
ScaledRound( Float32 value )
{
    return (Int32) ( value < 0.0f ? value - 0.5f : value + 0.5f );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString&
CRoundedBoxDrawing::GetDrawingName( void )
{GUCEF_TRACE;

    static const CString name = "gucef.roundedbox";
    return name;
}

/*-------------------------------------------------------------------------*/

VECTORGFX::TDrawingNoLockPtr
CRoundedBoxDrawing::Create( void )
{GUCEF_TRACE;

    VECTORGFX::TDrawingNoLockPtr drawing( GUCEF_NEW VECTORGFX::CDrawing() );
    drawing->SetSize( 32.0, 32.0 );
    VECTORGFX::CDrawingParameters& defaults = drawing->GetParameters();
    defaults.Set( "width", "32" );
    defaults.Set( "height", "32" );
    defaults.Set( "rtl", "0" );
    defaults.Set( "rtr", "0" );
    defaults.Set( "rbr", "0" );
    defaults.Set( "rbl", "0" );
    defaults.Set( "fill", "#00000000" );
    defaults.Set( "outline", "#00000000" );
    defaults.Set( "outlineWidth", "0" );

    // the fill takes the whole box, the outline is a stroke on a path that lies half its width inside
    VECTORGFX::CDrawingNode* fill = drawing->AddNode( GUCEF_NEW VECTORGFX::CDrawingNode() );
    fill->geometry = VECTORGFX::DRAWINGGEOMETRY_PATH;
    fill->pathData = MakePathData( "0" );
    fill->style.base.fill.SetSolid( VECTORGFX::CDrawingValue( "$fill" ) );

    VECTORGFX::CDrawingNode* outline = drawing->AddNode( GUCEF_NEW VECTORGFX::CDrawingNode() );
    outline->geometry = VECTORGFX::DRAWINGGEOMETRY_PATH;
    outline->pathData = MakePathData( "$outlineWidth/2" );
    outline->style.base.fill.SetNone();
    outline->style.base.stroke.SetSolid( VECTORGFX::CDrawingValue( "$outline" ) );
    outline->style.base.strokeWidth = VECTORGFX::CDrawingValue( "$outlineWidth" );
    return drawing;
}

/*-------------------------------------------------------------------------*/

bool
CRoundedBoxDrawing::ParseRadii( const CString& radii, Float32 values[ 4 ] )
{GUCEF_TRACE;

    values[ 0 ] = values[ 1 ] = values[ 2 ] = values[ 3 ] = 0.0f;
    if ( radii.IsNULLOrEmpty() )
        return false;
    CString::StringVector parts = radii.ParseElements( ',', false );
    if ( 1 == parts.size() )
    {
        values[ 0 ] = values[ 1 ] = values[ 2 ] = values[ 3 ] = CORE::StringToFloat( parts[ 0 ], 0.0f );
        return true;
    }
    if ( 4 != parts.size() )
        return false;
    for ( UInt32 i=0; i<4; ++i )
        values[ i ] = CORE::StringToFloat( parts[ i ], 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CRoundedBoxDrawing::MakeParameters( const CString& radii, const CColour& fill, const CColour& outline, Int32 outlineWidth, Float32 scale )
{GUCEF_TRACE;

    Float32 values[ 4 ];
    ParseRadii( radii, values );
    const char* names[ 4 ] = { "rtl", "rtr", "rbr", "rbl" };
    CString parameters;
    for ( UInt32 i=0; i<4; ++i )
    {
        parameters += names[ i ];
        parameters += '=';
        parameters += CORE::Int32ToString( ScaledRound( values[ i ] * scale ) );
        parameters += ';';
    }
    parameters += "fill=" + ColourText( fill );
    parameters += ";outline=" + ColourText( outline );
    parameters += ";outlineWidth=" + CORE::Int32ToString( outlineWidth > 0 ? ( ScaledRound( (Float32) outlineWidth * scale ) > 0 ? ScaledRound( (Float32) outlineWidth * scale ) : 1 ) : 0 );
    return parameters;
}

/*-------------------------------------------------------------------------*/

bool
CRoundedBoxDrawing::Paint( CGUIContext& context, const CRect& area, const CString& radii, const CColour& fill, const CColour& outline, Int32 outlineWidth, Float32 scale, CDrawSurface::TCommandVector& commands )
{GUCEF_TRACE;

    if ( area.IsEmpty() || !context.HasVectorDrawing( GetDrawingName() ) )
        return false;

    CString parameters = "width=" + CORE::Int32ToString( area.width ) + ";height=" + CORE::Int32ToString( area.height ) + ";";
    parameters += MakeParameters( radii, fill, outline, outlineWidth, scale );

    CDrawSurface::TCommand command;
    command.type = CDrawSurface::COMMAND_VECTOR;
    command.image = GetDrawingName();
    command.rect = area;
    command.text = parameters;
    command.x0 = (Int32) CDrawSurface::VECTORFIT_UNITS;
    command.y0 = (Int32) context.GetVectorRevision();
    command.colour = CColour( 255, 255, 255, 255 );
    commands.push_back( command );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
