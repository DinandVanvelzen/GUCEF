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

#include <string.h>

#include "gucefVECTORGFX_CDrawingPaint.h"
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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Pair( Float64 x, Float64 y )
{
    return DrawingNumberText( x ) + " " + DrawingNumberText( y );
}

bool
ReadPair( const CORE::CDataNode& node, const char* name, Float64& x, Float64& y )
{
    GUCEF::vector< Float64 > v;
    if ( !DrawingReadNumbers( node, name, v ) || ( !v.empty() && 2 != v.size() ) )
        return false;
    if ( 2 == v.size() )
    {
        x = v[ 0 ];
        y = v[ 1 ];
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDrawingPaint::CDrawingPaint( void )
    : m_kind( DRAWINGPAINT_UNSET ) ,
      m_colour()                   ,
      m_x0( 0.0 )                  ,
      m_y0( 0.0 )                  ,
      m_x1( 1.0 )                  ,
      m_y1( 0.0 )                  ,
      m_radius( 0.5 )              ,
      m_focalX( 0.5 )              ,
      m_focalY( 0.5 )              ,
      m_spread( SPREAD_PAD )       ,
      m_boundingBox( true )        ,
      m_stops()                    ,
      m_noiseSeed()                ,
      m_noiseScale()               ,
      m_noiseOctaves()             ,
      m_noisePersistence()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDrawingPaint::~CDrawingPaint()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::Unset( void )
{GUCEF_TRACE;

    *this = CDrawingPaint();
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetNone( void )
{GUCEF_TRACE;

    *this = CDrawingPaint();
    m_kind = DRAWINGPAINT_NONE;
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetSolid( const CDrawingValue& colour )
{GUCEF_TRACE;

    *this = CDrawingPaint();
    m_kind = DRAWINGPAINT_SOLID;
    m_colour = colour;
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetLinear( Float64 x0, Float64 y0, Float64 x1, Float64 y1 )
{GUCEF_TRACE;

    *this = CDrawingPaint();
    m_kind = DRAWINGPAINT_LINEAR;
    m_x0 = x0;
    m_y0 = y0;
    m_x1 = x1;
    m_y1 = y1;
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetRadial( Float64 cx, Float64 cy, Float64 radius )
{GUCEF_TRACE;

    SetRadial( cx, cy, radius, cx, cy );
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetRadial( Float64 cx, Float64 cy, Float64 radius, Float64 fx, Float64 fy )
{GUCEF_TRACE;

    *this = CDrawingPaint();
    m_kind = DRAWINGPAINT_RADIAL;
    m_x0 = cx;
    m_y0 = cy;
    m_radius = radius;
    m_focalX = fx;
    m_focalY = fy;
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::AddStop( Float32 offset, const CDrawingValue& colour )
{GUCEF_TRACE;

    SStop stop;
    stop.offset = offset;
    stop.colour = colour;
    m_stops.push_back( stop );
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetNoise( const CDrawingValue& seed, const CDrawingValue& scale, const CDrawingValue& octaves, const CDrawingValue& persistence )
{GUCEF_TRACE;

    *this = CDrawingPaint();
    m_kind = DRAWINGPAINT_NOISE;
    m_boundingBox = false;      // the grain has the size of the drawing's units, not of the shape
    m_noiseSeed = seed;
    m_noiseScale = scale;
    m_noiseOctaves = octaves;
    m_noisePersistence = persistence;
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetSpread( TSpreadMode spread )
{GUCEF_TRACE;

    m_spread = spread;
}

/*-------------------------------------------------------------------------*/

void
CDrawingPaint::SetObjectBoundingBox( bool boundingBox )
{GUCEF_TRACE;

    m_boundingBox = boundingBox;
}

/*-------------------------------------------------------------------------*/

TDrawingPaintKind
CDrawingPaint::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingPaint::IsVisible( void ) const
{GUCEF_TRACE;

    return DRAWINGPAINT_SOLID == m_kind || DRAWINGPAINT_LINEAR == m_kind || DRAWINGPAINT_RADIAL == m_kind || DRAWINGPAINT_NOISE == m_kind;
}

/*-------------------------------------------------------------------------*/

const CDrawingValue&
CDrawingPaint::GetColour( void ) const
{GUCEF_TRACE;

    return m_colour;
}

/*-------------------------------------------------------------------------*/

const GUCEF::vector< CDrawingPaint::SStop >&
CDrawingPaint::GetStops( void ) const
{GUCEF_TRACE;

    return m_stops;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingPaint::operator==( const CDrawingPaint& other ) const
{GUCEF_TRACE;

    if ( m_kind != other.m_kind || !( m_colour == other.m_colour ) || m_x0 != other.m_x0 || m_y0 != other.m_y0 || m_x1 != other.m_x1 || m_y1 != other.m_y1 ||
         m_radius != other.m_radius || m_focalX != other.m_focalX || m_focalY != other.m_focalY || m_spread != other.m_spread ||
         m_boundingBox != other.m_boundingBox || m_stops.size() != other.m_stops.size() || !( m_noiseSeed == other.m_noiseSeed ) || !( m_noiseScale == other.m_noiseScale ) ||
         !( m_noiseOctaves == other.m_noiseOctaves ) || !( m_noisePersistence == other.m_noisePersistence ) )
        return false;
    for ( size_t i=0; i<m_stops.size(); ++i )
    {
        if ( m_stops[ i ].offset != other.m_stops[ i ].offset || !( m_stops[ i ].colour == other.m_stops[ i ].colour ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingPaint::Resolve( const CDrawingParameters& parameters, Float64 boundsX, Float64 boundsY, Float64 boundsWidth, Float64 boundsHeight, CPaint& paint ) const
{GUCEF_TRACE;

    SRgba8 colour;
    if ( DRAWINGPAINT_SOLID == m_kind )
    {
        if ( !m_colour.ResolveColour( parameters, colour ) )
            return false;
        paint.SetSolid( colour );
        return true;
    }
    if ( DRAWINGPAINT_LINEAR != m_kind && DRAWINGPAINT_RADIAL != m_kind && DRAWINGPAINT_NOISE != m_kind )
        return false;

    CGradient& gradient = paint.GetGradient();
    gradient.Clear();
    UInt32 resolved = 0;
    for ( size_t i=0; i<m_stops.size(); ++i )
    {
        if ( m_stops[ i ].colour.ResolveColour( parameters, colour ) )
        {
            gradient.AddStop( m_stops[ i ].offset, colour );
            ++resolved;
        }
    }
    if ( resolved < 2 )
        return false;
    if ( DRAWINGPAINT_NOISE == m_kind )
        paint.SetNoise( (UInt32) (Int64) m_noiseSeed.ResolveNumber( parameters, 0.0 ), m_noiseScale.ResolveNumber( parameters, 1.0 ),
                        (UInt32) m_noiseOctaves.ResolveNumber( parameters, 1.0 ), m_noisePersistence.ResolveNumber( parameters, 0.5 ) );
    else if ( DRAWINGPAINT_LINEAR == m_kind )
        paint.SetLinearGradient( m_x0, m_y0, m_x1, m_y1 );
    else
        paint.SetRadialGradient( m_x0, m_y0, m_radius, m_focalX, m_focalY );
    paint.SetSpread( m_spread );
    if ( m_boundingBox && boundsWidth > 0.0 && boundsHeight > 0.0 )
        paint.SetPaintTransform( CAffine2D::Translation( boundsX, boundsY ).Multiply( CAffine2D::Scaling( boundsWidth, boundsHeight ) ) );
    else
        paint.SetPaintTransform( CAffine2D() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingPaint::Write( CORE::CDataNode& parent, const char* name ) const
{GUCEF_TRACE;

    switch ( m_kind )
    {
        case DRAWINGPAINT_UNSET:
            return true;
        case DRAWINGPAINT_NONE:
            return parent.SetAttribute( name, CORE::CVariant( CORE::CString( "none" ) ) );
        case DRAWINGPAINT_SOLID:
            return parent.SetAttribute( name, CORE::CVariant( m_colour.ToString() ) );
        default:
            break;
    }
    CORE::CDataNode* node = parent.AddChild( name );
    if ( GUCEF_NULL == node )
        return false;
    if ( DRAWINGPAINT_NOISE == m_kind )
    {
        node->SetAttribute( "type", CORE::CVariant( CORE::CString( "noise" ) ) );
        DrawingWriteText( *node, "seed", m_noiseSeed.ToString() );
        DrawingWriteText( *node, "scale", m_noiseScale.ToString() );
        DrawingWriteText( *node, "octaves", m_noiseOctaves.ToString() );
        DrawingWriteText( *node, "persistence", m_noisePersistence.ToString() );
    }
    else if ( DRAWINGPAINT_LINEAR == m_kind )
    {
        node->SetAttribute( "type", CORE::CVariant( CORE::CString( "linear" ) ) );
        node->SetAttribute( "from", CORE::CVariant( Pair( m_x0, m_y0 ) ) );
        node->SetAttribute( "to", CORE::CVariant( Pair( m_x1, m_y1 ) ) );
    }
    else
    {
        node->SetAttribute( "type", CORE::CVariant( CORE::CString( "radial" ) ) );
        node->SetAttribute( "centre", CORE::CVariant( Pair( m_x0, m_y0 ) ) );
        node->SetAttribute( "radius", CORE::CVariant( DrawingNumberText( m_radius ) ) );
        node->SetAttribute( "focus", CORE::CVariant( Pair( m_focalX, m_focalY ) ) );
    }
    node->SetAttribute( "spread", CORE::CVariant( CORE::CString( SPREAD_REPEAT == m_spread ? "repeat" : ( SPREAD_REFLECT == m_spread ? "reflect" : "pad" ) ) ) );
    node->SetAttribute( "units", CORE::CVariant( CORE::CString( m_boundingBox ? "box" : "user" ) ) );
    CORE::CDataNode* stops = node->AddChild( "stops" );
    if ( GUCEF_NULL == stops )
        return false;
    for ( size_t i=0; i<m_stops.size(); ++i )
    {
        CORE::CDataNode* stop = stops->AddChild( "stop" );
        if ( GUCEF_NULL == stop )
            return false;
        stop->SetAttribute( "offset", CORE::CVariant( DrawingNumberText( m_stops[ i ].offset ) ) );
        stop->SetAttribute( "colour", CORE::CVariant( m_stops[ i ].colour.ToString() ) );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDrawingPaint::Read( const CORE::CDataNode& parent, const char* name )
{GUCEF_TRACE;

    if ( parent.IsAttribute( name ) )
    {
        const CORE::CString text = parent.GetAttributeValue( name ).AsString();
        if ( text == "none" )
            SetNone();
        else
            SetSolid( CDrawingValue( text ) );
        return true;
    }
    const CORE::CDataNode* node = parent.FindChild( name );
    if ( GUCEF_NULL == node )
        return false;

    const CORE::CString type = DrawingReadText( *node, "type", "linear" );
    CDrawingPaint read;
    read.m_kind = type == "radial" ? DRAWINGPAINT_RADIAL : ( type == "noise" ? DRAWINGPAINT_NOISE : DRAWINGPAINT_LINEAR );
    if ( DRAWINGPAINT_NOISE == read.m_kind )
    {
        read.m_noiseSeed = CDrawingValue( DrawingReadText( *node, "seed", "0" ) );
        read.m_noiseScale = CDrawingValue( DrawingReadText( *node, "scale", "1" ) );
        read.m_noiseOctaves = CDrawingValue( DrawingReadText( *node, "octaves", "1" ) );
        read.m_noisePersistence = CDrawingValue( DrawingReadText( *node, "persistence", "0.5" ) );
    }
    else if ( DRAWINGPAINT_LINEAR == read.m_kind )
    {
        if ( !ReadPair( *node, "from", read.m_x0, read.m_y0 ) || !ReadPair( *node, "to", read.m_x1, read.m_y1 ) )
            return false;
    }
    else
    {
        read.m_focalX = read.m_focalY = Float64( 0.0 );
        if ( !ReadPair( *node, "centre", read.m_x0, read.m_y0 ) )
            return false;
        read.m_focalX = read.m_x0;
        read.m_focalY = read.m_y0;
        if ( !ReadPair( *node, "focus", read.m_focalX, read.m_focalY ) )
            return false;
        if ( node->IsAttribute( "radius" ) && !CSvgPathData::ParseNumber( node->GetAttributeValue( "radius" ).AsString(), read.m_radius ) )
            return false;
    }
    const CORE::CString spread = DrawingReadText( *node, "spread", "pad" );
    read.m_spread = spread == "repeat" ? SPREAD_REPEAT : ( spread == "reflect" ? SPREAD_REFLECT : SPREAD_PAD );
    read.m_boundingBox = DrawingReadText( *node, "units", DRAWINGPAINT_NOISE == read.m_kind ? "user" : "box" ) != "user";
    const CORE::CDataNode* stops = node->FindChild( "stops" );
    for ( const CORE::CDataNode* stop = GUCEF_NULL != stops ? stops->GetFirstChild() : GUCEF_NULL; GUCEF_NULL != stop; stop = stop->GetNext() )
    {
        Float64 offset = 0.0;
        if ( !CSvgPathData::ParseNumber( DrawingReadText( *stop, "offset", "0" ), offset ) )
            return false;
        read.AddStop( (Float32) offset, CDrawingValue( DrawingReadText( *stop, "colour" ) ) );
    }
    *this = read;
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
