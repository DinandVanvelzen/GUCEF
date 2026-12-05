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

#include "gucefVECTORGFX_CFlattenedPath.h"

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

CFlattenedPath::CFlattenedPath( void )
    : m_points()      ,
      m_starts()      ,
      m_closed()      ,
      m_openStart( 0 ) ,
      m_inContour( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFlattenedPath::~CFlattenedPath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CFlattenedPath::Clear( void )
{GUCEF_TRACE;

    m_points.clear();
    m_starts.clear();
    m_closed.clear();
    m_openStart = 0;
    m_inContour = false;
}

/*-------------------------------------------------------------------------*/

void
CFlattenedPath::BeginContour( void )
{GUCEF_TRACE;

    if ( m_inContour )
        EndContour( false );
    m_openStart = (UInt32) ( m_points.size() / 2 );
    m_inContour = true;
}

/*-------------------------------------------------------------------------*/

void
CFlattenedPath::AddPoint( Float64 x, Float64 y )
{GUCEF_TRACE;

    if ( !m_inContour )
        BeginContour();
    m_points.push_back( x );
    m_points.push_back( y );
}

/*-------------------------------------------------------------------------*/

void
CFlattenedPath::EndContour( bool closed )
{GUCEF_TRACE;

    if ( !m_inContour )
        return;
    m_inContour = false;
    const UInt32 count = (UInt32) ( m_points.size() / 2 ) - m_openStart;
    if ( count < 2 )
    {
        // a single point has no extent: dropped
        m_points.resize( (size_t) m_openStart * 2 );
        return;
    }
    m_starts.push_back( m_openStart );
    m_closed.push_back( closed ? 1 : 0 );
}

/*-------------------------------------------------------------------------*/

UInt32
CFlattenedPath::GetContourCount( void ) const
{
    return (UInt32) m_starts.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CFlattenedPath::GetContourStart( UInt32 contour ) const
{
    return contour < m_starts.size() ? m_starts[ contour ] : 0;
}

/*-------------------------------------------------------------------------*/

UInt32
CFlattenedPath::GetContourPointCount( UInt32 contour ) const
{
    if ( contour >= m_starts.size() )
        return 0;
    const UInt32 end = contour + 1 < m_starts.size() ? m_starts[ contour + 1 ] : (UInt32) ( m_points.size() / 2 );
    return end - m_starts[ contour ];
}

/*-------------------------------------------------------------------------*/

bool
CFlattenedPath::IsContourClosed( UInt32 contour ) const
{
    return contour < m_closed.size() && 0 != m_closed[ contour ];
}

/*-------------------------------------------------------------------------*/

UInt32
CFlattenedPath::GetPointCount( void ) const
{
    return (UInt32) ( m_points.size() / 2 );
}

/*-------------------------------------------------------------------------*/

const Float64*
CFlattenedPath::GetPoints( void ) const
{
    return m_points.empty() ? GUCEF_NULL : &m_points[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CFlattenedPath::GetBounds( Float64& minX, Float64& minY, Float64& maxX, Float64& maxY ) const
{GUCEF_TRACE;

    if ( m_points.empty() )
        return false;
    minX = maxX = m_points[ 0 ];
    minY = maxY = m_points[ 1 ];
    for ( size_t i=2; i+1<m_points.size(); i+=2 )
    {
        if ( m_points[ i ] < minX ) minX = m_points[ i ];
        if ( m_points[ i ] > maxX ) maxX = m_points[ i ];
        if ( m_points[ i + 1 ] < minY ) minY = m_points[ i + 1 ];
        if ( m_points[ i + 1 ] > maxY ) maxY = m_points[ i + 1 ];
    }
    return true;
}

void
CFlattenedPath::AssignTransformed( const CFlattenedPath& src, const SAffine2D& transform )
{GUCEF_TRACE;

    if ( this == &src )
    {
        for ( size_t i=0; i+1<m_points.size(); i+=2 )
            transform.Apply( m_points[ i ], m_points[ i + 1 ], m_points[ i ], m_points[ i + 1 ] );
        return;
    }
    m_points.resize( src.m_points.size() );
    for ( size_t i=0; i+1<src.m_points.size(); i+=2 )
        transform.Apply( src.m_points[ i ], src.m_points[ i + 1 ], m_points[ i ], m_points[ i + 1 ] );
    m_starts = src.m_starts;
    m_closed = src.m_closed;
    m_openStart = src.m_openStart;
    m_inContour = src.m_inContour;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace VECTORGFX */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
