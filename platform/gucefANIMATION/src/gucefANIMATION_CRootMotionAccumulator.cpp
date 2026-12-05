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

#include <math.h>

#include "gucefANIMATION_CRootMotionAccumulator.h"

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

/** Rotates the planar part ( x, z ) about +Y by 'yaw' (right-handed: a quarter turn takes +Z to +X) */
static void
RotatePlanar( Float64 yaw, Float64 x, Float64 z, Float64& outX, Float64& outZ ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const Float64 c = cos( yaw );
    const Float64 s = sin( yaw );
    outX = x * c + z * s;
    outZ = z * c - x * s;
}

/*-------------------------------------------------------------------------*/

static bool
IsFinite( Float64 value ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0.0 == value - value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRootMotionAccumulator::CRootMotionAccumulator( void )
    : m_x( 0.0 )
    , m_y( 0.0 )
    , m_z( 0.0 )
    , m_yaw( 0.0 )
    , m_weight( 0.0 )
    , m_totalX( 0.0 )
    , m_totalY( 0.0 )
    , m_totalZ( 0.0 )
    , m_totalYaw( 0.0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CRootMotionAccumulator::Begin( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_x = 0.0;
    m_y = 0.0;
    m_z = 0.0;
    m_yaw = 0.0;
    m_weight = 0.0;
}

/*-------------------------------------------------------------------------*/

void
CRootMotionAccumulator::Add( const SRootMotionSample& delta, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !( weight > 0.0f ) || !IsFinite( weight ) )
        return;
    if ( !IsFinite( delta.x ) || !IsFinite( delta.y ) || !IsFinite( delta.z ) || !IsFinite( delta.yaw ) )
        return;
    m_x += static_cast< Float64 >( delta.x ) * weight;
    m_y += static_cast< Float64 >( delta.y ) * weight;
    m_z += static_cast< Float64 >( delta.z ) * weight;
    m_yaw += static_cast< Float64 >( delta.yaw ) * weight;
    m_weight += weight;
}

/*-------------------------------------------------------------------------*/

bool
CRootMotionAccumulator::HasDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_weight > 0.0;
}

/*-------------------------------------------------------------------------*/

Float32
CRootMotionAccumulator::GetTotalWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< Float32 >( m_weight );
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionAccumulator::GetDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SRootMotionSample out;
    if ( m_weight > 0.0 )
    {
        const Float64 scale = 1.0 / m_weight;
        out.x = static_cast< Float32 >( m_x * scale );
        out.y = static_cast< Float32 >( m_y * scale );
        out.z = static_cast< Float32 >( m_z * scale );
        out.yaw = static_cast< Float32 >( m_yaw * scale );
    }
    return out;
}

/*-------------------------------------------------------------------------*/

void
CRootMotionAccumulator::End( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !( m_weight > 0.0 ) )
        return;
    const Float64 scale = 1.0 / m_weight;
    Float64 x = 0.0;
    Float64 z = 0.0;
    RotatePlanar( m_totalYaw, m_x * scale, m_z * scale, x, z );
    m_totalX += x;
    m_totalY += m_y * scale;
    m_totalZ += z;
    m_totalYaw += m_yaw * scale;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionAccumulator::GetTotal( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SRootMotionSample out;
    out.x = static_cast< Float32 >( m_totalX );
    out.y = static_cast< Float32 >( m_totalY );
    out.z = static_cast< Float32 >( m_totalZ );
    out.yaw = static_cast< Float32 >( m_totalYaw );
    return out;
}

/*-------------------------------------------------------------------------*/

void
CRootMotionAccumulator::ResetTotal( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_totalX = 0.0;
    m_totalY = 0.0;
    m_totalZ = 0.0;
    m_totalYaw = 0.0;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionAccumulator::Compose( const SRootMotionSample& first, const SRootMotionSample& second ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float64 x = 0.0;
    Float64 z = 0.0;
    RotatePlanar( first.yaw, second.x, second.z, x, z );
    SRootMotionSample out;
    out.x = static_cast< Float32 >( first.x + x );
    out.y = first.y + second.y;
    out.z = static_cast< Float32 >( first.z + z );
    out.yaw = first.yaw + second.yaw;
    return out;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionAccumulator::Invert( const SRootMotionSample& motion ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float64 x = 0.0;
    Float64 z = 0.0;
    RotatePlanar( -motion.yaw, motion.x, motion.z, x, z );
    SRootMotionSample out;
    out.x = static_cast< Float32 >( -x );
    out.y = -motion.y;
    out.z = static_cast< Float32 >( -z );
    out.yaw = -motion.yaw;
    return out;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionAccumulator::Repeat( const SRootMotionSample& motion, Float64 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( !IsFinite( count ) || 0.0 == count )
        return SRootMotionSample();
    if ( count < 0.0 )
        return Repeat( Invert( motion ), -count );

    // the planar part sums the translation turned by 0, yaw, 2 yaw, ...: with c = z + i x a turn multiplies by
    // e^( i yaw ), and the sum of the powers is ( 1 - e^( i n yaw ) ) / ( 1 - e^( i yaw ) )
    const Float64 yaw = motion.yaw;
    Float64 sumRe = count;
    Float64 sumIm = 0.0;
    const Float64 dRe = 1.0 - cos( yaw );
    const Float64 dIm = -sin( yaw );
    const Float64 dd = dRe * dRe + dIm * dIm;
    if ( dd > 1.0e-14 )
    {
        const Float64 nRe = 1.0 - cos( count * yaw );
        const Float64 nIm = -sin( count * yaw );
        sumRe = ( nRe * dRe + nIm * dIm ) / dd;
        sumIm = ( nIm * dRe - nRe * dIm ) / dd;
    }
    const Float64 cRe = motion.z;
    const Float64 cIm = motion.x;
    SRootMotionSample out;
    out.z = static_cast< Float32 >( sumRe * cRe - sumIm * cIm );
    out.x = static_cast< Float32 >( sumRe * cIm + sumIm * cRe );
    out.y = static_cast< Float32 >( count * motion.y );
    out.yaw = static_cast< Float32 >( count * yaw );
    return out;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CRootMotionAccumulator::Difference( const SRootMotionSample& from, const SRootMotionSample& to ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Float64 x = 0.0;
    Float64 z = 0.0;
    RotatePlanar( -from.yaw, static_cast< Float64 >( to.x ) - from.x, static_cast< Float64 >( to.z ) - from.z, x, z );
    SRootMotionSample out;
    out.x = static_cast< Float32 >( x );
    out.y = to.y - from.y;
    out.z = static_cast< Float32 >( z );
    out.yaw = to.yaw - from.yaw;
    return out;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
