/*
 *  gucefGEOMETRY: GUCEF module providing geometry: shapes, spaces and spatial queries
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
#include <math.h>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GEOMETRY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Removes the entries of one layer from 'items', keeping the order of the rest; no allocation */
template < typename TItem >
void
RemoveLayer( GUCEF::vector< TItem >& items, UInt8 layer )
{
    size_t kept = 0;
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( items[ i ].layer != layer )
        {
            if ( kept != i )
                items[ kept ] = items[ i ];
            ++kept;
        }
    }
    items.resize( kept );
}

/*-------------------------------------------------------------------------*/

template < typename TItem >
void
AddLayerBits( const GUCEF::vector< TItem >& items, UInt32& mask )
{
    for ( size_t i=0; i<items.size(); ++i )
        mask |= (UInt32) 1 << ( items[ i ].layer & 31 );
}

/*-------------------------------------------------------------------------*/

template < typename TItem >
UInt32
CountLayer( const GUCEF::vector< TItem >& items, UInt8 layer )
{
    UInt32 count = 0;
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( items[ i ].layer == layer )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

template < typename TItem >
UInt32
CountFlags( const GUCEF::vector< TItem >& items, UInt8 flags )
{
    UInt32 count = 0;
    for ( size_t i=0; i<items.size(); ++i )
    {
        if ( ( items[ i ].flags & flags ) == flags )
            ++count;
    }
    return count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDebugDrawList::CDebugDrawList( void )
    : m_segments()
    , m_triangles()
    , m_spheres()
    , m_labels()
    , m_text()
    , m_layerMask( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::Reserve( UInt32 segments, UInt32 triangles, UInt32 spheres, UInt32 labels, UInt32 textBytes )
{GUCEF_TRACE;

    m_segments.reserve( segments );
    m_triangles.reserve( triangles );
    m_spheres.reserve( spheres );
    m_labels.reserve( labels );
    m_text.reserve( textBytes );
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::Clear( void )
{GUCEF_TRACE;

    m_segments.clear();
    m_triangles.clear();
    m_spheres.clear();
    m_labels.clear();
    m_text.clear();
    m_layerMask = 0;
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::ClearLayer( UInt8 layer )
{GUCEF_TRACE;

    RemoveLayer( m_segments, layer );
    RemoveLayer( m_triangles, layer );
    RemoveLayer( m_spheres, layer );
    RemoveLayer( m_labels, layer );
    if ( m_labels.empty() )
        m_text.clear();
    RecomputeLayerMask();
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::RecomputeLayerMask( void )
{GUCEF_TRACE;

    m_layerMask = 0;
    AddLayerBits( m_segments, m_layerMask );
    AddLayerBits( m_triangles, m_layerMask );
    AddLayerBits( m_spheres, m_layerMask );
    AddLayerBits( m_labels, m_layerMask );
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::AddSegment( const TPoint& start, const TPoint& end, UInt32 colour, UInt8 layer, UInt8 flags )
{
    SSegment segment;
    segment.start = start;
    segment.end = end;
    segment.colour = colour;
    segment.layer = (UInt8) ( layer & 31 );
    segment.flags = flags;
    m_segments.push_back( segment );
    m_layerMask |= (UInt32) 1 << segment.layer;
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::AddTriangle( const TPoint& a, const TPoint& b, const TPoint& c, UInt32 colour, UInt8 layer, UInt8 flags )
{
    STriangle triangle;
    triangle.a = a;
    triangle.b = b;
    triangle.c = c;
    triangle.colour = colour;
    triangle.layer = (UInt8) ( layer & 31 );
    triangle.flags = flags;
    m_triangles.push_back( triangle );
    m_layerMask |= (UInt32) 1 << triangle.layer;
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::AddSphere( const TPoint& centre, Float32 radius, UInt32 colour, UInt8 layer, UInt8 flags )
{
    SSphere sphere;
    sphere.centre = centre;
    sphere.radius = radius;
    sphere.colour = colour;
    sphere.layer = (UInt8) ( layer & 31 );
    sphere.flags = flags;
    m_spheres.push_back( sphere );
    m_layerMask |= (UInt32) 1 << sphere.layer;
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::AddLabel( const TPoint& position, const char* text, UInt32 length, UInt32 colour, UInt8 layer, UInt8 flags )
{GUCEF_TRACE;

    if ( GUCEF_NULL == text )
    {
        text = "";
        length = 0;
    }
    if ( 0xFFFFFFFF == length )
        length = (UInt32) strlen( text );

    SLabel label;
    label.position = position;
    label.textOffset = (UInt32) m_text.size();
    label.textLength = length;
    label.colour = colour;
    label.layer = (UInt8) ( layer & 31 );
    label.flags = flags;
    m_text.insert( m_text.end(), text, text + length );
    m_text.push_back( '\0' );
    m_labels.push_back( label );
    m_layerMask |= (UInt32) 1 << label.layer;
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::AddLabel( const TPoint& position, const CORE::CString& text, UInt32 colour, UInt8 layer, UInt8 flags )
{GUCEF_TRACE;

    const UInt32 bytes = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    AddLabel( position, text.C_String(), bytes, colour, layer, flags );
}

/*-------------------------------------------------------------------------*/

void
CDebugDrawList::AddCircle( const TPoint& centre, const TVector& axis, Float32 radius, UInt32 segmentCount, UInt32 colour, UInt8 layer, UInt8 flags )
{GUCEF_TRACE;

    const Float32 axisLength = axis.GetLength();
    if ( !( 0.0f < axisLength ) || segmentCount < 3 )
        return;
    const TVector n = axis / axisLength;

    /* a perpendicular from the axis component of smallest magnitude */
    TVector helper = TVector::UnitX();
    if ( fabsf( n.y ) < fabsf( n.x ) && fabsf( n.y ) <= fabsf( n.z ) )
        helper = TVector::UnitY();
    else if ( fabsf( n.z ) < fabsf( n.x ) )
        helper = TVector::UnitZ();
    const TVector u = n.Cross( helper ).Normalized();
    const TVector v = n.Cross( u );

    const Float32 step = 6.28318530717958647692f / (Float32) segmentCount;
    TPoint previous = centre + u * radius;
    for ( UInt32 i=1; i<=segmentCount; ++i )
    {
        const Float32 angle = step * (Float32) ( i % segmentCount );
        const TPoint next = centre + u * ( radius * cosf( angle ) ) + v * ( radius * sinf( angle ) );
        AddSegment( previous, next, colour, layer, flags );
        previous = next;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDebugDrawList::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_segments.empty() && m_triangles.empty() && m_spheres.empty() && m_labels.empty();
}

/*-------------------------------------------------------------------------*/

UInt32
CDebugDrawList::GetPrimitiveCount( UInt8 layer ) const
{GUCEF_TRACE;

    return CountLayer( m_segments, layer ) + CountLayer( m_triangles, layer ) + CountLayer( m_spheres, layer ) + CountLayer( m_labels, layer );
}

/*-------------------------------------------------------------------------*/

UInt32
CDebugDrawList::GetPrimitiveCountWithFlags( UInt8 flags ) const
{GUCEF_TRACE;

    return CountFlags( m_segments, flags ) + CountFlags( m_triangles, flags ) + CountFlags( m_spheres, flags ) + CountFlags( m_labels, flags );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GEOMETRY */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
