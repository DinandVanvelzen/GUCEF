/*
 *  AssetWorkbenchLib: the camera that holds a whole motion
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

#include "AssetWorkbenchLib_CPhotoboothFraming.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const Float64 DegreesToRadians = 3.14159265358979323846 / 180.0;

inline Float64
Smaller( Float64 a, Float64 b )
{
    return a < b ? a : b;
}

inline Float64
Larger( Float64 a, Float64 b )
{
    return a > b ? a : b;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhotoboothFraming::CPhotoboothFraming( Float32 yaw, Float32 pitch, Float32 fieldOfViewDegrees, Float32 aspect, bool orthographic, Float32 fill )
    : m_tangentX( 1.0 )
    , m_tangentY( 1.0 )
    , m_orthographic( orthographic )
    , m_fill( fill > 0.01f && fill <= 1.0f ? (Float64) fill : 1.0 )
    , m_pointCount( 0 )
    , m_minimum()
    , m_maximum()
    , m_left( 0.0 )
    , m_rightSide( 0.0 )
    , m_bottom( 0.0 )
    , m_top( 0.0 )
{GUCEF_TRACE;

    // the axes of COrbitController::GetBasis() at these angles
    const Float64 sinYaw = sin( (Float64) yaw ), cosYaw = cos( (Float64) yaw );
    const Float64 sinPitch = sin( (Float64) pitch ), cosPitch = cos( (Float64) pitch );
    m_forward[ 0 ] = -cosPitch * sinYaw;
    m_forward[ 1 ] = -sinPitch;
    m_forward[ 2 ] = -cosPitch * cosYaw;
    m_right[ 0 ] = cosYaw;
    m_right[ 1 ] = 0.0;
    m_right[ 2 ] = -sinYaw;
    m_up[ 0 ] = -sinPitch * sinYaw;
    m_up[ 1 ] = cosPitch;
    m_up[ 2 ] = -sinPitch * cosYaw;

    m_tangentY = tan( 0.5 * (Float64) fieldOfViewDegrees * DegreesToRadians );
    m_tangentX = m_tangentY * (Float64) aspect;
    for ( UInt32 i=0; i<3; ++i )
        m_viewMinimum[ i ] = m_viewMaximum[ i ] = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothFraming::ToView( const TVector& point, Float64& x, Float64& y, Float64& z ) const
{GUCEF_TRACE;

    x = m_right[ 0 ] * point.x + m_right[ 1 ] * point.y + m_right[ 2 ] * point.z;
    y = m_up[ 0 ] * point.x + m_up[ 1 ] * point.y + m_up[ 2 ] * point.z;
    z = m_forward[ 0 ] * point.x + m_forward[ 1 ] * point.y + m_forward[ 2 ] * point.z;
}

/*-------------------------------------------------------------------------*/

void
CPhotoboothFraming::AddPoint( const TVector& point )
{GUCEF_TRACE;

    Float64 v[ 3 ];
    ToView( point, v[ 0 ], v[ 1 ], v[ 2 ] );
    const Float64 reachX = v[ 2 ] * m_tangentX * m_fill;
    const Float64 reachY = v[ 2 ] * m_tangentY * m_fill;
    if ( 0 == m_pointCount++ )
    {
        m_minimum = m_maximum = point;
        for ( UInt32 i=0; i<3; ++i )
            m_viewMinimum[ i ] = m_viewMaximum[ i ] = v[ i ];
        m_left = v[ 0 ] + reachX;
        m_rightSide = v[ 0 ] - reachX;
        m_bottom = v[ 1 ] + reachY;
        m_top = v[ 1 ] - reachY;
        return;
    }
    m_minimum.x = point.x < m_minimum.x ? point.x : m_minimum.x;
    m_minimum.y = point.y < m_minimum.y ? point.y : m_minimum.y;
    m_minimum.z = point.z < m_minimum.z ? point.z : m_minimum.z;
    m_maximum.x = point.x > m_maximum.x ? point.x : m_maximum.x;
    m_maximum.y = point.y > m_maximum.y ? point.y : m_maximum.y;
    m_maximum.z = point.z > m_maximum.z ? point.z : m_maximum.z;
    for ( UInt32 i=0; i<3; ++i )
    {
        m_viewMinimum[ i ] = Smaller( m_viewMinimum[ i ], v[ i ] );
        m_viewMaximum[ i ] = Larger( m_viewMaximum[ i ], v[ i ] );
    }
    m_left = Smaller( m_left, v[ 0 ] + reachX );
    m_rightSide = Larger( m_rightSide, v[ 0 ] - reachX );
    m_bottom = Smaller( m_bottom, v[ 1 ] + reachY );
    m_top = Larger( m_top, v[ 1 ] - reachY );
}

/*-------------------------------------------------------------------------*/

UInt32
CPhotoboothFraming::GetPointCount( void ) const
{GUCEF_TRACE;

    return m_pointCount;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothFraming::GetBounds( TVector& minimum, TVector& maximum ) const
{GUCEF_TRACE;

    if ( 0 == m_pointCount )
        return false;
    minimum = m_minimum;
    maximum = m_maximum;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothFraming::Solve( TVector& target, Float32& distance ) const
{GUCEF_TRACE;

    if ( 0 == m_pointCount || !( m_tangentX > 0.0 ) || !( m_tangentY > 0.0 ) )
        return false;

    // nothing touches the camera: a margin of a tenth of the radius of what is seen
    Float64 radius = 0.0;
    for ( UInt32 i=0; i<3; ++i )
        radius += ( m_viewMaximum[ i ] - m_viewMinimum[ i ] ) * ( m_viewMaximum[ i ] - m_viewMinimum[ i ] );
    radius = 0.5 * sqrt( radius );
    const Float64 margin = Larger( 0.1 * radius, 1e-4 );
    const Float64 nearest = m_viewMinimum[ 2 ] - margin;
    const Float64 middle = 0.5 * ( m_viewMinimum[ 2 ] + m_viewMaximum[ 2 ] );

    Float64 eye[ 3 ];
    Float64 away = 0.0;
    if ( m_orthographic )
    {
        const Float64 halfHeight = 0.5 * Larger( m_viewMaximum[ 1 ] - m_viewMinimum[ 1 ], ( m_viewMaximum[ 0 ] - m_viewMinimum[ 0 ] ) * m_tangentY / m_tangentX ) / m_fill;
        eye[ 0 ] = 0.5 * ( m_viewMinimum[ 0 ] + m_viewMaximum[ 0 ] );
        eye[ 1 ] = 0.5 * ( m_viewMinimum[ 1 ] + m_viewMaximum[ 1 ] );
        away = Larger( halfHeight, 1e-4 ) / m_tangentY;
        eye[ 2 ] = Smaller( middle - away, nearest );
    }
    else
    {
        // x - ex <= tx * ( z - ez ) and ex - x <= tx * ( z - ez ) for every point, the same for y: the two sides meet at the
        // nearest place the camera can have, and the middle between them is where it stands
        const Float64 byX = ( m_left - m_rightSide ) / ( 2.0 * m_tangentX * m_fill );
        const Float64 byY = ( m_bottom - m_top ) / ( 2.0 * m_tangentY * m_fill );
        eye[ 0 ] = 0.5 * ( m_left + m_rightSide );
        eye[ 1 ] = 0.5 * ( m_bottom + m_top );
        eye[ 2 ] = Smaller( Smaller( byX, byY ), nearest );
        away = middle - eye[ 2 ];
    }

    // the target is on the axis of the view, in the middle of what is seen
    const Float64 depth = eye[ 2 ] + away;
    target.x = (Float32) ( eye[ 0 ] * m_right[ 0 ] + eye[ 1 ] * m_up[ 0 ] + depth * m_forward[ 0 ] );
    target.y = (Float32) ( eye[ 0 ] * m_right[ 1 ] + eye[ 1 ] * m_up[ 1 ] + depth * m_forward[ 1 ] );
    target.z = (Float32) ( eye[ 0 ] * m_right[ 2 ] + eye[ 1 ] * m_up[ 2 ] + depth * m_forward[ 2 ] );
    distance = (Float32) away;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPhotoboothFraming::Project( const TVector& point, const TVector& target, Float32 distance, Float32& x, Float32& y ) const
{GUCEF_TRACE;

    Float64 p[ 3 ], t[ 3 ];
    ToView( point, p[ 0 ], p[ 1 ], p[ 2 ] );
    ToView( target, t[ 0 ], t[ 1 ], t[ 2 ] );
    const Float64 depth = m_orthographic ? (Float64) distance : p[ 2 ] - ( t[ 2 ] - (Float64) distance );
    if ( !( depth > 1e-9 ) )
        return false;
    x = (Float32) ( 0.5 + 0.5 * ( p[ 0 ] - t[ 0 ] ) / ( depth * m_tangentX ) );
    y = (Float32) ( 0.5 - 0.5 * ( p[ 1 ] - t[ 1 ] ) / ( depth * m_tangentY ) );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
