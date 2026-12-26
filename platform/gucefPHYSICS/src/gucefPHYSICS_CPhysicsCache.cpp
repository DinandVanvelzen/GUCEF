/*
 *  gucefPHYSICS: GUCEF module providing rigid-body physics simulation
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

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#include "gucefPHYSICS_CPhysicsCache.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      HELPERS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

// GUCEF_STRUCT_JUSTIFIED: static shortest-arc quaternion Slerp helper for cache playback
struct SCacheQuatHelpers
{
    static void Slerp( const Float32 a[ 4 ], const Float32 b[ 4 ], Float32 t, Float32 out[ 4 ] )
    {
        Float32 bx = b[ 0 ], by = b[ 1 ], bz = b[ 2 ], bw = b[ 3 ];
        Float32 dot = a[ 0 ] * bx + a[ 1 ] * by + a[ 2 ] * bz + a[ 3 ] * bw;
        if ( dot < 0.0f )
        {
            dot = -dot;
            bx = -bx; by = -by; bz = -bz; bw = -bw;
        }
        if ( dot > 0.9995f )
        {
            out[ 0 ] = a[ 0 ] + ( bx - a[ 0 ] ) * t;
            out[ 1 ] = a[ 1 ] + ( by - a[ 1 ] ) * t;
            out[ 2 ] = a[ 2 ] + ( bz - a[ 2 ] ) * t;
            out[ 3 ] = a[ 3 ] + ( bw - a[ 3 ] ) * t;
        }
        else
        {
            const Float32 theta0 = acosf( dot );
            const Float32 theta = theta0 * t;
            const Float32 sinTheta = sinf( theta );
            const Float32 sinTheta0 = sinf( theta0 );
            const Float32 s0 = cosf( theta ) - dot * sinTheta / sinTheta0;
            const Float32 s1 = sinTheta / sinTheta0;
            out[ 0 ] = s0 * a[ 0 ] + s1 * bx;
            out[ 1 ] = s0 * a[ 1 ] + s1 * by;
            out[ 2 ] = s0 * a[ 2 ] + s1 * bz;
            out[ 3 ] = s0 * a[ 3 ] + s1 * bw;
        }
        const Float32 len = sqrtf( out[ 0 ] * out[ 0 ] + out[ 1 ] * out[ 1 ] + out[ 2 ] * out[ 2 ] + out[ 3 ] * out[ 3 ] );
        if ( len > 1e-6f )
        {
            out[ 0 ] /= len; out[ 1 ] /= len; out[ 2 ] /= len; out[ 3 ] /= len;
        }
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsCache::CPhysicsCache( void )
    : m_recording( false )
    , m_frames()
    , m_splitEvents()
{
}

CPhysicsCache::~CPhysicsCache()
{
}

void
CPhysicsCache::BeginRecord( void )
{
    m_recording = true;
    m_frames.clear();
    m_splitEvents.clear();
}

void
CPhysicsCache::CaptureFrame( const SPhysicsCacheFrame& frame )
{
    if ( !m_recording )
        return;
    m_frames.push_back( frame );
}

void
CPhysicsCache::RecordSplitEvent( const SPhysicsCacheSplitEvent& splitEvent )
{
    if ( !m_recording )
        return;
    m_splitEvents.push_back( splitEvent );
}

void
CPhysicsCache::EndRecord( void )
{
    m_recording = false;
}

Float32
CPhysicsCache::GetDurationSeconds( void ) const
{
    if ( m_frames.empty() )
        return 0.0f;
    return m_frames[ m_frames.size() - 1U ].m_timeSeconds;
}

bool
CPhysicsCache::SaveToBuffer( CORE::CDynamicBuffer& outBuffer ) const
{
    outBuffer.Clear( true );
    CORE::CBinaryWireWriter writer( outBuffer );

    writer.WriteFixed32( CacheMagic );
    writer.WriteFixed32( FormatVersion );
    writer.WriteFixed32( static_cast< UInt32 >( m_frames.size() ) );
    for ( size_t fi = 0; fi < m_frames.size(); ++fi )
    {
        const SPhysicsCacheFrame& f = m_frames[ fi ];
        writer.WriteFloat32( f.m_timeSeconds );
        writer.WriteFixed32( static_cast< UInt32 >( f.m_poses.size() ) );
        for ( size_t pi = 0; pi < f.m_poses.size(); ++pi )
        {
            const SPhysicsCacheBodyPose& p = f.m_poses[ pi ];
            writer.WriteFixed32( p.m_bodyIndex );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( p.m_pos[ k ] );
            for ( UInt32 k = 0U; k < 4U; ++k ) writer.WriteFloat32( p.m_quat[ k ] );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( p.m_linVel[ k ] );
            writer.WriteBool( p.m_active );
        }
        writer.WriteFixed32( static_cast< UInt32 >( f.m_deformableVertices.size() ) );
        for ( size_t vi = 0; vi < f.m_deformableVertices.size(); ++vi )
            writer.WriteFloat32( f.m_deformableVertices[ vi ] );
    }

    writer.WriteFixed32( static_cast< UInt32 >( m_splitEvents.size() ) );
    for ( size_t si = 0; si < m_splitEvents.size(); ++si )
    {
        const SPhysicsCacheSplitEvent& ev = m_splitEvents[ si ];
        writer.WriteFloat32( ev.m_timestamp );
        writer.WriteFixed32( ev.m_sourceClusterId );
        writer.WriteFixed32( ev.m_newClusterId );
        writer.WriteFixed32( static_cast< UInt32 >( ev.m_chunkIndices.size() ) );
        for ( size_t ci = 0; ci < ev.m_chunkIndices.size(); ++ci )
            writer.WriteFixed32( ev.m_chunkIndices[ ci ] );
    }

    return !writer.HasFailed();
}

bool
CPhysicsCache::SaveToAccess( CORE::CIOAccess& access ) const
{
    CORE::CDynamicBuffer buf;
    if ( !SaveToBuffer( buf ) )
        return false;
    return access.Write( buf.GetConstBufferPtr(), buf.GetDataSize(), 1U ) == 1U;
}

bool
CPhysicsCache::LoadFromBuffer( const CORE::CDynamicBuffer& buffer )
{
    CORE::CBinaryWireReader reader( buffer );
    UInt32 magic = 0U;
    UInt32 version = 0U;
    if ( !reader.ReadFixed32( magic ) || magic != CacheMagic )
        return false;
    if ( !reader.ReadFixed32( version ) || version != FormatVersion )
        return false;

    m_frames.clear();
    m_splitEvents.clear();

    UInt32 frameCount = 0U;
    if ( !reader.ReadFixed32( frameCount ) )
        return false;
    m_frames.resize( frameCount );
    for ( UInt32 fi = 0U; fi < frameCount; ++fi )
    {
        SPhysicsCacheFrame& f = m_frames[ fi ];
        UInt32 poseCount = 0U;
        if ( !reader.ReadFloat32( f.m_timeSeconds ) || !reader.ReadFixed32( poseCount ) )
            return false;
        f.m_poses.resize( poseCount );
        for ( UInt32 pi = 0U; pi < poseCount; ++pi )
        {
            SPhysicsCacheBodyPose& p = f.m_poses[ pi ];
            if ( !reader.ReadFixed32( p.m_bodyIndex ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( p.m_pos[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 4U; ++k ) if ( !reader.ReadFloat32( p.m_quat[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( p.m_linVel[ k ] ) ) return false;
            if ( !reader.ReadBool( p.m_active ) ) return false;
        }
        UInt32 vertCount = 0U;
        if ( !reader.ReadFixed32( vertCount ) ) return false;
        f.m_deformableVertices.resize( vertCount );
        for ( UInt32 vi = 0U; vi < vertCount; ++vi )
            if ( !reader.ReadFloat32( f.m_deformableVertices[ vi ] ) ) return false;
    }

    UInt32 splitCount = 0U;
    if ( !reader.ReadFixed32( splitCount ) )
        return false;
    m_splitEvents.resize( splitCount );
    for ( UInt32 si = 0U; si < splitCount; ++si )
    {
        SPhysicsCacheSplitEvent& ev = m_splitEvents[ si ];
        UInt32 chunkCount = 0U;
        if ( !reader.ReadFloat32( ev.m_timestamp ) || !reader.ReadFixed32( ev.m_sourceClusterId ) ||
             !reader.ReadFixed32( ev.m_newClusterId ) || !reader.ReadFixed32( chunkCount ) )
            return false;
        ev.m_chunkIndices.resize( chunkCount );
        for ( UInt32 ci = 0U; ci < chunkCount; ++ci )
            if ( !reader.ReadFixed32( ev.m_chunkIndices[ ci ] ) ) return false;
    }

    m_recording = false;
    return !reader.HasFailed();
}

bool
CPhysicsCache::LoadFromAccess( CORE::CIOAccess& access )
{
    const UInt64 size64 = access.GetSize();
    if ( size64 == 0ULL )
        return false;
    CORE::CDynamicBuffer buf;
    buf.SetBufferSize( static_cast< UInt32 >( size64 ), false );
    buf.SetDataSize( static_cast< UInt32 >( size64 ) );
    access.Setpos( 0U );
    if ( access.Read( buf.GetBufferPtr(), static_cast< UInt32 >( size64 ), 1U ) != 1U )
        return false;
    return LoadFromBuffer( buf );
}

bool
CPhysicsCache::EvaluateFrame( Float32 timeSeconds,
                              GUCEF::vector< SPhysicsCacheBodyPose >& outPoses,
                              GUCEF::vector< SPhysicsCacheSplitEvent >& outSplitEvents,
                              bool interpolate ) const
{
    outPoses.clear();
    outSplitEvents.clear();
    if ( m_frames.empty() )
        return false;

    for ( size_t si = 0; si < m_splitEvents.size(); ++si )
    {
        if ( m_splitEvents[ si ].m_timestamp <= timeSeconds )
            outSplitEvents.push_back( m_splitEvents[ si ] );
    }

    if ( timeSeconds <= m_frames[ 0 ].m_timeSeconds )
    {
        outPoses = m_frames[ 0 ].m_poses;
        return true;
    }
    const size_t last = m_frames.size() - 1U;
    if ( timeSeconds >= m_frames[ last ].m_timeSeconds )
    {
        outPoses = m_frames[ last ].m_poses;
        return true;
    }

    /* Binary search for bracketing frames [lo, lo + 1] */
    size_t lo = 0;
    size_t hi = last;
    while ( hi - lo > 1U )
    {
        const size_t mid = lo + ( hi - lo ) / 2U;
        if ( m_frames[ mid ].m_timeSeconds <= timeSeconds )
            lo = mid;
        else
            hi = mid;
    }

    const SPhysicsCacheFrame& fA = m_frames[ lo ];
    const SPhysicsCacheFrame& fB = m_frames[ hi ];
    if ( !interpolate || fabsf( timeSeconds - fA.m_timeSeconds ) < 1e-6f )
    {
        outPoses = fA.m_poses;
        return true;
    }
    const Float32 span = fB.m_timeSeconds - fA.m_timeSeconds;
    const Float32 alpha = ( span > 1e-6f ) ? ( ( timeSeconds - fA.m_timeSeconds ) / span ) : 0.0f;

    outPoses = fA.m_poses;
    for ( size_t i = 0; i < outPoses.size(); ++i )
    {
        for ( size_t j = 0; j < fB.m_poses.size(); ++j )
        {
            if ( fB.m_poses[ j ].m_bodyIndex == outPoses[ i ].m_bodyIndex )
            {
                const SPhysicsCacheBodyPose& pb = fB.m_poses[ j ];
                for ( UInt32 k = 0U; k < 3U; ++k )
                {
                    outPoses[ i ].m_pos[ k ] = fA.m_poses[ i ].m_pos[ k ] + ( pb.m_pos[ k ] - fA.m_poses[ i ].m_pos[ k ] ) * alpha;
                    outPoses[ i ].m_linVel[ k ] = fA.m_poses[ i ].m_linVel[ k ] + ( pb.m_linVel[ k ] - fA.m_poses[ i ].m_linVel[ k ] ) * alpha;
                }
                SCacheQuatHelpers::Slerp( fA.m_poses[ i ].m_quat, pb.m_quat, alpha, outPoses[ i ].m_quat );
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

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
