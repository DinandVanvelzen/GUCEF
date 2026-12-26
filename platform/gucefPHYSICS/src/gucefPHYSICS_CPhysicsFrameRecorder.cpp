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

#ifndef GUCEF_CORE_CBINARYWIREWRITER_H
#include "gucefCORE_CBinaryWireWriter.h"
#define GUCEF_CORE_CBINARYWIREWRITER_H
#endif /* GUCEF_CORE_CBINARYWIREWRITER_H ? */

#ifndef GUCEF_CORE_CBINARYWIREREADER_H
#include "gucefCORE_CBinaryWireReader.h"
#define GUCEF_CORE_CBINARYWIREREADER_H
#endif /* GUCEF_CORE_CBINARYWIREREADER_H ? */

#include "gucefPHYSICS_CPhysicsFrameRecorder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsFrameRecorder::CPhysicsFrameRecorder( void )
    : m_sectionMask( PHYSICSTRACE_ALL )
    , m_recordedShapeIds()
{
}

CPhysicsFrameRecorder::~CPhysicsFrameRecorder()
{
}

void
CPhysicsFrameRecorder::Reset( void )
{
    m_recordedShapeIds.clear();
}

bool
CPhysicsFrameRecorder::HasRecordedShape( UInt64 shapeId ) const
{
    for ( size_t i = 0; i < m_recordedShapeIds.size(); ++i )
    {
        if ( m_recordedShapeIds[ i ] == shapeId )
            return true;
    }
    return false;
}

bool
CPhysicsFrameRecorder::WriteFrame( const SPhysicsTraceFrame& frame, CORE::CDynamicBuffer& outBuffer )
{
    const UInt32 startOffset = outBuffer.GetDataSize();
    CORE::CBinaryWireWriter writer( outBuffer, startOffset );
    const UInt32 activeMask = frame.m_sectionMask & m_sectionMask;

    writer.WriteFixed32( TraceMagic );
    writer.WriteFixed32( FormatVersion );
    writer.WriteFixed64( frame.m_stepIndex );
    writer.WriteFloat64( frame.m_simTime );
    writer.WriteFloat32( frame.m_dt );
    writer.WriteFixed32( frame.m_worldKindId );
    writer.WriteFixed32( activeMask );

    /* Shape registry delta table (only shapes not yet written in this stream) */
    UInt32 newShapeCount = 0U;
    for ( size_t i = 0; i < frame.m_shapes.size(); ++i )
    {
        if ( !HasRecordedShape( frame.m_shapes[ i ].m_shapeId ) )
            ++newShapeCount;
    }
    writer.WriteFixed32( newShapeCount );
    for ( size_t i = 0; i < frame.m_shapes.size(); ++i )
    {
        const SPhysicsTraceShapeEntry& sh = frame.m_shapes[ i ];
        if ( HasRecordedShape( sh.m_shapeId ) )
            continue;
        writer.WriteFixed64( sh.m_shapeId );
        writer.WriteFixed32( sh.m_shapeType );
        writer.WriteFloat32( sh.m_extents[ 0 ] );
        writer.WriteFloat32( sh.m_extents[ 1 ] );
        writer.WriteFloat32( sh.m_extents[ 2 ] );
        m_recordedShapeIds.push_back( sh.m_shapeId );
    }

    if ( ( activeMask & PHYSICSTRACE_BODIES ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_bodies.size() ) );
        for ( size_t i = 0; i < frame.m_bodies.size(); ++i )
        {
            const SPhysicsTraceBodyEntry& b = frame.m_bodies[ i ];
            writer.WriteFixed32( b.m_bodyIndex );
            writer.WriteFixed64( b.m_shapeId );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( b.m_pos[ k ] );
            for ( UInt32 k = 0U; k < 4U; ++k ) writer.WriteFloat32( b.m_quat[ k ] );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( b.m_linVel[ k ] );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( b.m_angVel[ k ] );
            writer.WriteFixed32( b.m_islandId );
            writer.WriteFixed32( b.m_colorId );
            writer.WriteBool( b.m_sleeping );
        }
    }

    if ( ( activeMask & PHYSICSTRACE_CONTACTS ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_contacts.size() ) );
        for ( size_t i = 0; i < frame.m_contacts.size(); ++i )
        {
            const SPhysicsTraceContactEntry& c = frame.m_contacts[ i ];
            writer.WriteFixed32( c.m_bodyA );
            writer.WriteFixed32( c.m_bodyB );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( c.m_point[ k ] );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( c.m_normal[ k ] );
            writer.WriteFloat32( c.m_normalImpulse );
            writer.WriteFloat32( c.m_tangentImpulse );
        }
    }

    if ( ( activeMask & PHYSICSTRACE_FORCE_REPORTS ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_forceReports.size() ) );
        for ( size_t i = 0; i < frame.m_forceReports.size(); ++i )
        {
            const SPhysicsTraceContactEntry& c = frame.m_forceReports[ i ];
            writer.WriteFixed32( c.m_bodyA );
            writer.WriteFixed32( c.m_bodyB );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( c.m_point[ k ] );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( c.m_normal[ k ] );
            writer.WriteFloat32( c.m_normalImpulse );
            writer.WriteFloat32( c.m_tangentImpulse );
        }
    }

    if ( ( activeMask & PHYSICSTRACE_JOINTS ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_joints.size() ) );
        for ( size_t i = 0; i < frame.m_joints.size(); ++i )
        {
            const SPhysicsTraceJointEntry& j = frame.m_joints[ i ];
            writer.WriteFixed32( j.m_jointIndex );
            writer.WriteFixed32( j.m_jointType );
            writer.WriteBool( j.m_broken );
            writer.WriteFloat32( j.m_reactionForce );
            writer.WriteFloat32( j.m_reactionTorque );
        }
    }

    if ( ( activeMask & PHYSICSTRACE_DEFORMABLES ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_deformableVertices.size() ) );
        for ( size_t i = 0; i < frame.m_deformableVertices.size(); ++i )
            writer.WriteFloat32( frame.m_deformableVertices[ i ] );
    }

    if ( ( activeMask & PHYSICSTRACE_SPLITS ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_splits.size() ) );
        for ( size_t i = 0; i < frame.m_splits.size(); ++i )
        {
            const SPhysicsTraceSplitEntry& sp = frame.m_splits[ i ];
            writer.WriteFixed32( sp.m_sourceClusterId );
            writer.WriteFixed32( sp.m_newClusterId );
            writer.WriteFloat32( sp.m_peakStrain );
            writer.WriteFixed32( sp.m_chunkCount );
        }
    }

    if ( ( activeMask & PHYSICSTRACE_DEBUG_LINES ) != 0U )
    {
        writer.WriteFixed32( static_cast< UInt32 >( frame.m_debugLines.size() ) );
        for ( size_t i = 0; i < frame.m_debugLines.size(); ++i )
        {
            const SPhysicsTraceDebugLine& ln = frame.m_debugLines[ i ];
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( ln.m_start[ k ] );
            for ( UInt32 k = 0U; k < 3U; ++k ) writer.WriteFloat32( ln.m_end[ k ] );
            writer.WriteFixed32( ln.m_rgba );
        }
    }

    return !writer.HasFailed();
}

bool
CPhysicsFrameRecorder::WriteFrameToAccess( const SPhysicsTraceFrame& frame, CORE::CIOAccess& access )
{
    CORE::CDynamicBuffer tmp;
    if ( !WriteFrame( frame, tmp ) )
        return false;
    return access.Write( tmp.GetConstBufferPtr(), tmp.GetDataSize(), 1U ) == 1U;
}

bool
CPhysicsFrameRecorder::ReadFrame( const CORE::CDynamicBuffer& buffer, UInt32& inOutOffset, SPhysicsTraceFrame& outFrame )
{
    outFrame = SPhysicsTraceFrame();
    if ( inOutOffset >= buffer.GetDataSize() )
        return false;

    CORE::CBinaryWireReader reader( buffer, inOutOffset );
    UInt32 magic = 0U;
    UInt32 version = 0U;
    if ( !reader.ReadFixed32( magic ) || magic != TraceMagic )
        return false;
    if ( !reader.ReadFixed32( version ) || version != FormatVersion )
        return false;

    if ( !reader.ReadFixed64( outFrame.m_stepIndex ) ||
         !reader.ReadFloat64( outFrame.m_simTime ) ||
         !reader.ReadFloat32( outFrame.m_dt ) ||
         !reader.ReadFixed32( outFrame.m_worldKindId ) ||
         !reader.ReadFixed32( outFrame.m_sectionMask ) )
        return false;

    UInt32 shapeCount = 0U;
    if ( !reader.ReadFixed32( shapeCount ) )
        return false;
    outFrame.m_shapes.resize( shapeCount );
    for ( UInt32 i = 0U; i < shapeCount; ++i )
    {
        SPhysicsTraceShapeEntry& sh = outFrame.m_shapes[ i ];
        if ( !reader.ReadFixed64( sh.m_shapeId ) ||
             !reader.ReadFixed32( sh.m_shapeType ) ||
             !reader.ReadFloat32( sh.m_extents[ 0 ] ) ||
             !reader.ReadFloat32( sh.m_extents[ 1 ] ) ||
             !reader.ReadFloat32( sh.m_extents[ 2 ] ) )
            return false;
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_BODIES ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_bodies.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            SPhysicsTraceBodyEntry& b = outFrame.m_bodies[ i ];
            if ( !reader.ReadFixed32( b.m_bodyIndex ) || !reader.ReadFixed64( b.m_shapeId ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( b.m_pos[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 4U; ++k ) if ( !reader.ReadFloat32( b.m_quat[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( b.m_linVel[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( b.m_angVel[ k ] ) ) return false;
            if ( !reader.ReadFixed32( b.m_islandId ) || !reader.ReadFixed32( b.m_colorId ) || !reader.ReadBool( b.m_sleeping ) ) return false;
        }
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_CONTACTS ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_contacts.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            SPhysicsTraceContactEntry& c = outFrame.m_contacts[ i ];
            if ( !reader.ReadFixed32( c.m_bodyA ) || !reader.ReadFixed32( c.m_bodyB ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( c.m_point[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( c.m_normal[ k ] ) ) return false;
            if ( !reader.ReadFloat32( c.m_normalImpulse ) || !reader.ReadFloat32( c.m_tangentImpulse ) ) return false;
        }
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_FORCE_REPORTS ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_forceReports.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            SPhysicsTraceContactEntry& c = outFrame.m_forceReports[ i ];
            if ( !reader.ReadFixed32( c.m_bodyA ) || !reader.ReadFixed32( c.m_bodyB ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( c.m_point[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( c.m_normal[ k ] ) ) return false;
            if ( !reader.ReadFloat32( c.m_normalImpulse ) || !reader.ReadFloat32( c.m_tangentImpulse ) ) return false;
        }
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_JOINTS ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_joints.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            SPhysicsTraceJointEntry& j = outFrame.m_joints[ i ];
            if ( !reader.ReadFixed32( j.m_jointIndex ) || !reader.ReadFixed32( j.m_jointType ) ||
                 !reader.ReadBool( j.m_broken ) || !reader.ReadFloat32( j.m_reactionForce ) || !reader.ReadFloat32( j.m_reactionTorque ) )
                return false;
        }
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_DEFORMABLES ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_deformableVertices.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
            if ( !reader.ReadFloat32( outFrame.m_deformableVertices[ i ] ) ) return false;
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_SPLITS ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_splits.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            SPhysicsTraceSplitEntry& sp = outFrame.m_splits[ i ];
            if ( !reader.ReadFixed32( sp.m_sourceClusterId ) || !reader.ReadFixed32( sp.m_newClusterId ) ||
                 !reader.ReadFloat32( sp.m_peakStrain ) || !reader.ReadFixed32( sp.m_chunkCount ) )
                return false;
        }
    }

    if ( ( outFrame.m_sectionMask & PHYSICSTRACE_DEBUG_LINES ) != 0U )
    {
        UInt32 n = 0U;
        if ( !reader.ReadFixed32( n ) ) return false;
        outFrame.m_debugLines.resize( n );
        for ( UInt32 i = 0U; i < n; ++i )
        {
            SPhysicsTraceDebugLine& ln = outFrame.m_debugLines[ i ];
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( ln.m_start[ k ] ) ) return false;
            for ( UInt32 k = 0U; k < 3U; ++k ) if ( !reader.ReadFloat32( ln.m_end[ k ] ) ) return false;
            if ( !reader.ReadFixed32( ln.m_rgba ) ) return false;
        }
    }

    inOutOffset = buffer.GetDataSize() - reader.GetRemaining();
    return !reader.HasFailed();
}

bool
CPhysicsFrameRecorder::ReadAllFramesFromAccess( CORE::CIOAccess& access, GUCEF::vector< SPhysicsTraceFrame >& outFrames )
{
    outFrames.clear();
    const UInt64 size64 = access.GetSize();
    if ( size64 == 0ULL )
        return true;
    CORE::CDynamicBuffer buf;
    buf.SetBufferSize( static_cast< UInt32 >( size64 ), false );
    buf.SetDataSize( static_cast< UInt32 >( size64 ) );
    access.Setpos( 0U );
    if ( access.Read( buf.GetBufferPtr(), static_cast< UInt32 >( size64 ), 1U ) != 1U )
        return false;

    UInt32 offset = 0U;
    while ( offset < buf.GetDataSize() )
    {
        SPhysicsTraceFrame frame;
        if ( !ReadFrame( buf, offset, frame ) )
            return false;
        outFrames.push_back( frame );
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
