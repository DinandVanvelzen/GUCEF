/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CRootMotionTrack.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
AreFinite( const Float32* values, UInt32 count )
{GUCEF_TRACE;

    if ( GUCEF_NULL == values )
        return false;
    for ( UInt32 i=0; i<count; ++i )
    {
        // x - x is 0 for every finite value only
        if ( !( 0.0f == values[ i ] - values[ i ] ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRootMotionTrack::CRootMotionTrack( void )
    : m_xz()
    , m_y()
    , m_yaw()
    , m_rate( 0.0f )
    , m_count( 0 )
    , m_flags( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CRootMotionTrack::Set( Float32 rate, UInt32 count, const Float32* xz, const Float32* y, const Float32* yaw, UInt32 flags )
{GUCEF_TRACE;

    const bool hasXZ = 0 != ( flags & ROOTMOTIONFLAG_EXTRACT_XZ );
    const bool hasY = 0 != ( flags & ROOTMOTIONFLAG_EXTRACT_Y );
    const bool hasYaw = 0 != ( flags & ROOTMOTIONFLAG_EXTRACT_YAW );
    if ( !( rate > 0.0f && rate <= 1.0e6f ) || 0 == count || count > 0x7FFFFFFFU / 2 || 0 != ( flags & ~static_cast< UInt32 >( ROOTMOTIONFLAG_ALL ) ) ||
         !( hasXZ || hasY || hasYaw ) )
        return false;
    if ( ( hasXZ && !AreFinite( xz, 2 * count ) ) || ( hasY && !AreFinite( y, count ) ) || ( hasYaw && !AreFinite( yaw, count ) ) )
        return false;

    TFloat32Vector newXZ;
    TFloat32Vector newY;
    TFloat32Vector newYaw;
    if ( hasXZ )
        newXZ.assign( xz, xz + 2 * count );
    if ( hasY )
        newY.assign( y, y + count );
    if ( hasYaw )
        newYaw.assign( yaw, yaw + count );
    m_xz.swap( newXZ );
    m_y.swap( newY );
    m_yaw.swap( newYaw );
    m_rate = rate;
    m_count = count;
    m_flags = flags;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRootMotionTrack::Clear( void )
{GUCEF_TRACE;

    m_xz.clear();
    m_y.clear();
    m_yaw.clear();
    m_rate = 0.0f;
    m_count = 0;
    m_flags = 0;
}

/*-------------------------------------------------------------------------*/

bool
CRootMotionTrack::IsEmpty( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0 == m_count;
}

/*-------------------------------------------------------------------------*/

UInt32
CRootMotionTrack::GetFlags( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_flags;
}

/*-------------------------------------------------------------------------*/

Float32
CRootMotionTrack::GetRate( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rate;
}

/*-------------------------------------------------------------------------*/

UInt32
CRootMotionTrack::GetSampleCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count;
}

/*-------------------------------------------------------------------------*/

Float32
CRootMotionTrack::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_count > 1 ? static_cast< Float32 >( m_count - 1 ) / m_rate : 0.0f;
}

/*-------------------------------------------------------------------------*/

const CRootMotionTrack::TFloat32Vector&
CRootMotionTrack::GetXZ( void ) const
{GUCEF_TRACE;

    return m_xz;
}

/*-------------------------------------------------------------------------*/

const CRootMotionTrack::TFloat32Vector&
CRootMotionTrack::GetY( void ) const
{GUCEF_TRACE;

    return m_y;
}

/*-------------------------------------------------------------------------*/

const CRootMotionTrack::TFloat32Vector&
CRootMotionTrack::GetYaw( void ) const
{GUCEF_TRACE;

    return m_yaw;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionTrack::Sample( Float32 time ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SRootMotionSample sample;
    if ( 0 == m_count )
        return sample;

    UInt32 a = 0;
    UInt32 b = 0;
    Float32 u = 0.0f;
    const Float32 position = time * m_rate;
    if ( position >= static_cast< Float32 >( m_count - 1 ) )
    {
        a = b = m_count - 1;
    }
    else
    if ( position > 0.0f )
    {
        a = static_cast< UInt32 >( position );
        b = a + 1;
        u = position - static_cast< Float32 >( a );
    }

    const Float32 v = 1.0f - u;
    if ( !m_xz.empty() )
    {
        sample.x = m_xz[ 2*a ] * v + m_xz[ 2*b ] * u;
        sample.z = m_xz[ 2*a+1 ] * v + m_xz[ 2*b+1 ] * u;
    }
    if ( !m_y.empty() )
        sample.y = m_y[ a ] * v + m_y[ b ] * u;
    if ( !m_yaw.empty() )
        sample.yaw = m_yaw[ a ] * v + m_yaw[ b ] * u;
    return sample;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
