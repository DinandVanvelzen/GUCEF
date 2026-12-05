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

#include "gucefVECTORGFX_CShapePath.h"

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

const Float64 Pi = 3.14159265358979323846;

inline void
Include( Float64 x, Float64 y, Float64& minX, Float64& minY, Float64& maxX, Float64& maxY )
{
    if ( x < minX ) minX = x;
    if ( x > maxX ) maxX = x;
    if ( y < minY ) minY = y;
    if ( y > maxY ) maxY = y;
}

inline Float64
Quad( Float64 p0, Float64 p1, Float64 p2, Float64 t )
{
    const Float64 u = 1.0 - t;
    return u * u * p0 + 2.0 * u * t * p1 + t * t * p2;
}

inline Float64
Cubic( Float64 p0, Float64 p1, Float64 p2, Float64 p3, Float64 t )
{
    const Float64 u = 1.0 - t;
    return u * u * u * p0 + 3.0 * u * u * t * p1 + 3.0 * u * t * t * p2 + t * t * t * p3;
}

/** The angle from vector ( ux, uy ) to ( vx, vy ), in ( -pi, pi ] */
Float64
AngleBetween( Float64 ux, Float64 uy, Float64 vx, Float64 vy )
{
    return atan2( ux * vy - uy * vx, ux * vx + uy * vy );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CShapePath::CShapePath( void )
    : m_commands()          ,
      m_points()            ,
      m_currentX( 0.0 )     ,
      m_currentY( 0.0 )     ,
      m_startX( 0.0 )       ,
      m_startY( 0.0 )       ,
      m_hasCurrent( false ) ,
      m_open( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CShapePath::CShapePath( const CShapePath& src )
    : m_commands( src.m_commands )       ,
      m_points( src.m_points )           ,
      m_currentX( src.m_currentX )       ,
      m_currentY( src.m_currentY )       ,
      m_startX( src.m_startX )           ,
      m_startY( src.m_startY )           ,
      m_hasCurrent( src.m_hasCurrent )   ,
      m_open( src.m_open )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CShapePath::~CShapePath()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CShapePath&
CShapePath::operator=( const CShapePath& src )
{GUCEF_TRACE;

    if ( this != &src )
    {
        m_commands = src.m_commands;
        m_points = src.m_points;
        m_currentX = src.m_currentX;
        m_currentY = src.m_currentY;
        m_startX = src.m_startX;
        m_startY = src.m_startY;
        m_hasCurrent = src.m_hasCurrent;
        m_open = src.m_open;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CShapePath::Clear( void )
{GUCEF_TRACE;

    m_commands.clear();
    m_points.clear();
    m_currentX = m_currentY = m_startX = m_startY = 0.0;
    m_hasCurrent = false;
    m_open = false;
}

/*-------------------------------------------------------------------------*/

bool
CShapePath::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_commands.empty();
}

/*-------------------------------------------------------------------------*/

void
CShapePath::AddCommand( TPathCommand command )
{
    m_commands.push_back( (UInt8) command );
}

/*-------------------------------------------------------------------------*/

void
CShapePath::AddPoint( Float64 x, Float64 y )
{
    m_points.push_back( x );
    m_points.push_back( y );
}

/*-------------------------------------------------------------------------*/

void
CShapePath::EnsureContour( void )
{
    if ( m_open )
        return;
    // the first segment of a path, or the first after a Close(): a contour starts at the current point
    const Float64 x = m_hasCurrent ? m_currentX : 0.0;
    const Float64 y = m_hasCurrent ? m_currentY : 0.0;
    MoveTo( x, y );
}

/*-------------------------------------------------------------------------*/

void
CShapePath::MoveTo( Float64 x, Float64 y )
{GUCEF_TRACE;

    // a move right after a move replaces it
    if ( !m_commands.empty() && PATHCOMMAND_MOVE_TO == m_commands.back() )
    {
        m_points[ m_points.size() - 2 ] = x;
        m_points[ m_points.size() - 1 ] = y;
    }
    else
    {
        AddCommand( PATHCOMMAND_MOVE_TO );
        AddPoint( x, y );
    }
    m_currentX = m_startX = x;
    m_currentY = m_startY = y;
    m_hasCurrent = true;
    m_open = true;
}

/*-------------------------------------------------------------------------*/

void
CShapePath::LineTo( Float64 x, Float64 y )
{GUCEF_TRACE;

    EnsureContour();
    AddCommand( PATHCOMMAND_LINE_TO );
    AddPoint( x, y );
    m_currentX = x;
    m_currentY = y;
}

/*-------------------------------------------------------------------------*/

void
CShapePath::QuadTo( Float64 controlX, Float64 controlY, Float64 x, Float64 y )
{GUCEF_TRACE;

    EnsureContour();
    AddCommand( PATHCOMMAND_QUAD_TO );
    AddPoint( controlX, controlY );
    AddPoint( x, y );
    m_currentX = x;
    m_currentY = y;
}

/*-------------------------------------------------------------------------*/

void
CShapePath::CubicTo( Float64 control1X, Float64 control1Y, Float64 control2X, Float64 control2Y, Float64 x, Float64 y )
{GUCEF_TRACE;

    EnsureContour();
    AddCommand( PATHCOMMAND_CUBIC_TO );
    AddPoint( control1X, control1Y );
    AddPoint( control2X, control2Y );
    AddPoint( x, y );
    m_currentX = x;
    m_currentY = y;
}

/*-------------------------------------------------------------------------*/

void
CShapePath::ArcTo( Float64 radiusX, Float64 radiusY, Float64 rotationDegrees, bool largeArc, bool sweep, Float64 x, Float64 y )
{GUCEF_TRACE;

    EnsureContour();
    const Float64 x1 = m_currentX;
    const Float64 y1 = m_currentY;
    if ( x1 == x && y1 == y )
        return;
    Float64 rx = fabs( radiusX );
    Float64 ry = fabs( radiusY );
    if ( 0.0 == rx || 0.0 == ry )
    {
        LineTo( x, y );
        return;
    }

    // the endpoint to centre conversion of the SVG specification (appendix F.6.5)
    const Float64 phi = rotationDegrees * Pi / 180.0;
    const Float64 cosPhi = cos( phi );
    const Float64 sinPhi = sin( phi );
    const Float64 dx = ( x1 - x ) / 2.0;
    const Float64 dy = ( y1 - y ) / 2.0;
    const Float64 x1p = cosPhi * dx + sinPhi * dy;
    const Float64 y1p = -sinPhi * dx + cosPhi * dy;
    const Float64 lambda = ( x1p * x1p ) / ( rx * rx ) + ( y1p * y1p ) / ( ry * ry );
    if ( lambda > 1.0 )
    {
        const Float64 scale = sqrt( lambda );
        rx *= scale;
        ry *= scale;
    }
    const Float64 rx2 = rx * rx, ry2 = ry * ry;
    const Float64 denominator = rx2 * y1p * y1p + ry2 * x1p * x1p;
    Float64 squared = denominator > 0.0 ? ( rx2 * ry2 - denominator ) / denominator : 0.0;
    if ( squared < 0.0 )
        squared = 0.0;
    const Float64 coefficient = ( largeArc == sweep ? -1.0 : 1.0 ) * sqrt( squared );
    const Float64 cxp = coefficient * ( rx * y1p / ry );
    const Float64 cyp = coefficient * ( -ry * x1p / rx );
    const Float64 cx = cosPhi * cxp - sinPhi * cyp + ( x1 + x ) / 2.0;
    const Float64 cy = sinPhi * cxp + cosPhi * cyp + ( y1 + y ) / 2.0;
    const Float64 theta1 = AngleBetween( 1.0, 0.0, ( x1p - cxp ) / rx, ( y1p - cyp ) / ry );
    Float64 delta = AngleBetween( ( x1p - cxp ) / rx, ( y1p - cyp ) / ry, ( -x1p - cxp ) / rx, ( -y1p - cyp ) / ry );
    if ( !sweep && delta > 0.0 )
        delta -= 2.0 * Pi;
    else
    if ( sweep && delta < 0.0 )
        delta += 2.0 * Pi;

    // cubic curves of at most a quarter turn each
    UInt32 segments = (UInt32) ceil( fabs( delta ) / ( Pi / 2.0 ) - 1e-9 );
    if ( 0 == segments )
        segments = 1;
    const Float64 step = delta / (Float64) segments;
    const Float64 alpha = 4.0 / 3.0 * tan( step / 4.0 );
    for ( UInt32 i=0; i<segments; ++i )
    {
        const Float64 t1 = theta1 + step * (Float64) i;
        const Float64 t2 = t1 + step;
        const Float64 c1 = cos( t1 ), s1 = sin( t1 ), c2 = cos( t2 ), s2 = sin( t2 );
        // control points and end point on the unit circle, then onto the rotated ellipse
        const Float64 px[ 3 ] = { c1 - alpha * s1, c2 + alpha * s2, c2 };
        const Float64 py[ 3 ] = { s1 + alpha * c1, s2 - alpha * c2, s2 };
        Float64 ox[ 3 ], oy[ 3 ];
        for ( UInt32 k=0; k<3; ++k )
        {
            ox[ k ] = cx + rx * cosPhi * px[ k ] - ry * sinPhi * py[ k ];
            oy[ k ] = cy + rx * sinPhi * px[ k ] + ry * cosPhi * py[ k ];
        }
        // the last piece ends exactly where the arc was asked to end
        if ( i + 1 == segments )
        {
            ox[ 2 ] = x;
            oy[ 2 ] = y;
        }
        CubicTo( ox[ 0 ], oy[ 0 ], ox[ 1 ], oy[ 1 ], ox[ 2 ], oy[ 2 ] );
    }
}

/*-------------------------------------------------------------------------*/

void
CShapePath::Close( void )
{GUCEF_TRACE;

    if ( !m_open )
        return;
    AddCommand( PATHCOMMAND_CLOSE );
    m_currentX = m_startX;
    m_currentY = m_startY;
    m_open = false;
}

/*-------------------------------------------------------------------------*/

void
CShapePath::Append( const CShapePath& other )
{GUCEF_TRACE;

    m_commands.insert( m_commands.end(), other.m_commands.begin(), other.m_commands.end() );
    m_points.insert( m_points.end(), other.m_points.begin(), other.m_points.end() );
    if ( other.m_hasCurrent )
    {
        m_currentX = other.m_currentX; m_currentY = other.m_currentY;
        m_startX = other.m_startX; m_startY = other.m_startY;
        m_hasCurrent = true;
        m_open = other.m_open;
    }
}

/*-------------------------------------------------------------------------*/

void
CShapePath::Transform( const CAffine2D& transform )
{GUCEF_TRACE;

    for ( size_t i=0; i+1<m_points.size(); i+=2 )
        transform.Apply( m_points[ i ], m_points[ i + 1 ], m_points[ i ], m_points[ i + 1 ] );
    if ( m_hasCurrent )
    {
        transform.Apply( m_currentX, m_currentY, m_currentX, m_currentY );
        transform.Apply( m_startX, m_startY, m_startX, m_startY );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CShapePath::GetCommandCount( void ) const
{
    return (UInt32) m_commands.size();
}

/*-------------------------------------------------------------------------*/

TPathCommand
CShapePath::GetCommand( UInt32 index ) const
{
    return index < m_commands.size() ? (TPathCommand) m_commands[ index ] : PATHCOMMAND_CLOSE;
}

/*-------------------------------------------------------------------------*/

UInt32
CShapePath::GetPointCount( void ) const
{
    return (UInt32) ( m_points.size() / 2 );
}

/*-------------------------------------------------------------------------*/

const UInt8*
CShapePath::GetCommandData( void ) const
{
    return m_commands.empty() ? GUCEF_NULL : &m_commands[ 0 ];
}

/*-------------------------------------------------------------------------*/

const Float64*
CShapePath::GetPointData( void ) const
{
    return m_points.empty() ? GUCEF_NULL : &m_points[ 0 ];
}

/*-------------------------------------------------------------------------*/

bool
CShapePath::GetCurrentPoint( Float64& x, Float64& y ) const
{
    x = m_currentX;
    y = m_currentY;
    return m_hasCurrent;
}

/*-------------------------------------------------------------------------*/

bool
CShapePath::GetBounds( Float64& minX, Float64& minY, Float64& maxX, Float64& maxY ) const
{GUCEF_TRACE;

    if ( m_points.empty() )
        return false;
    minX = minY = 1e300;
    maxX = maxY = -1e300;
    const Float64* p = &m_points[ 0 ];
    Float64 cx = 0.0, cy = 0.0, sx = 0.0, sy = 0.0;
    for ( size_t i=0; i<m_commands.size(); ++i )
    {
        switch ( m_commands[ i ] )
        {
            case PATHCOMMAND_MOVE_TO :
            {
                cx = sx = p[ 0 ]; cy = sy = p[ 1 ];
                Include( cx, cy, minX, minY, maxX, maxY );
                p += 2;
                break;
            }
            case PATHCOMMAND_LINE_TO :
            {
                cx = p[ 0 ]; cy = p[ 1 ];
                Include( cx, cy, minX, minY, maxX, maxY );
                p += 2;
                break;
            }
            case PATHCOMMAND_QUAD_TO :
            {
                // the extremum of each axis: the derivative of a quadratic has one root
                for ( UInt32 axis=0; axis<2; ++axis )
                {
                    const Float64 p0 = axis ? cy : cx, p1 = p[ axis ], p2 = p[ 2 + axis ];
                    const Float64 denominator = p0 - 2.0 * p1 + p2;
                    if ( 0.0 != denominator )
                    {
                        const Float64 t = ( p0 - p1 ) / denominator;
                        if ( t > 0.0 && t < 1.0 )
                            Include( Quad( cx, p[ 0 ], p[ 2 ], t ), Quad( cy, p[ 1 ], p[ 3 ], t ), minX, minY, maxX, maxY );
                    }
                }
                cx = p[ 2 ]; cy = p[ 3 ];
                Include( cx, cy, minX, minY, maxX, maxY );
                p += 4;
                break;
            }
            case PATHCOMMAND_CUBIC_TO :
            {
                // the derivative of a cubic is a quadratic per axis: its roots in ( 0, 1 ) are the extrema
                for ( UInt32 axis=0; axis<2; ++axis )
                {
                    const Float64 p0 = axis ? cy : cx, p1 = p[ axis ], p2 = p[ 2 + axis ], p3 = p[ 4 + axis ];
                    const Float64 a = -p0 + 3.0 * p1 - 3.0 * p2 + p3;
                    const Float64 b = 2.0 * ( p0 - 2.0 * p1 + p2 );
                    const Float64 c = p1 - p0;
                    Float64 roots[ 2 ];
                    UInt32 count = 0;
                    if ( fabs( a ) < 1e-12 )
                    {
                        if ( 0.0 != b )
                            roots[ count++ ] = -c / b;
                    }
                    else
                    {
                        const Float64 discriminant = b * b - 4.0 * a * c;
                        if ( discriminant >= 0.0 )
                        {
                            const Float64 root = sqrt( discriminant );
                            roots[ count++ ] = ( -b + root ) / ( 2.0 * a );
                            roots[ count++ ] = ( -b - root ) / ( 2.0 * a );
                        }
                    }
                    for ( UInt32 r=0; r<count; ++r )
                    {
                        const Float64 t = roots[ r ];
                        if ( t > 0.0 && t < 1.0 )
                            Include( Cubic( cx, p[ 0 ], p[ 2 ], p[ 4 ], t ), Cubic( cy, p[ 1 ], p[ 3 ], p[ 5 ], t ), minX, minY, maxX, maxY );
                    }
                }
                cx = p[ 4 ]; cy = p[ 5 ];
                Include( cx, cy, minX, minY, maxX, maxY );
                p += 6;
                break;
            }
            case PATHCOMMAND_CLOSE :
            {
                cx = sx; cy = sy;
                break;
            }
            default :
            {
                break;
            }
        }
    }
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
