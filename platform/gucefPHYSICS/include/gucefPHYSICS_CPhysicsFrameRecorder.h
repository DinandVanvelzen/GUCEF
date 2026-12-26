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

#ifndef GUCEF_PHYSICS_CPHYSICSFRAMERECORDER_H
#define GUCEF_PHYSICS_CPHYSICSFRAMERECORDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_PHYSICS_MACROS_H
#include "gucefPHYSICS_macros.h"
#define GUCEF_PHYSICS_MACROS_H
#endif /* GUCEF_PHYSICS_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EPhysicsTraceSectionFlags
{
    PHYSICSTRACE_NONE          = 0 ,
    PHYSICSTRACE_BODIES        = 1 << 0 ,
    PHYSICSTRACE_CONTACTS      = 1 << 1 ,
    PHYSICSTRACE_FORCE_REPORTS = 1 << 2 ,
    PHYSICSTRACE_JOINTS        = 1 << 3 ,
    PHYSICSTRACE_DEFORMABLES   = 1 << 4 ,
    PHYSICSTRACE_SPLITS        = 1 << 5 ,
    PHYSICSTRACE_DEBUG_LINES   = 1 << 6 ,
    PHYSICSTRACE_ALL           = 0x7FU
};
typedef UInt32 TPhysicsTraceSectionFlags;

// GUCEF_STRUCT_JUSTIFIED: serializable shape delta table entry for trace deduplication
struct SPhysicsTraceShapeEntry
{
    UInt64 m_shapeId;
    UInt32 m_shapeType;
    Float32 m_extents[ 3 ];

    SPhysicsTraceShapeEntry( void )
        : m_shapeId( 0ULL )
        , m_shapeType( 0U )
    {
        m_extents[ 0 ] = 0.0f;
        m_extents[ 1 ] = 0.0f;
        m_extents[ 2 ] = 0.0f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: serializable body snapshot entry in a binary trace frame
struct SPhysicsTraceBodyEntry
{
    UInt32 m_bodyIndex;
    UInt64 m_shapeId;
    Float32 m_pos[ 3 ];
    Float32 m_quat[ 4 ];
    Float32 m_linVel[ 3 ];
    Float32 m_angVel[ 3 ];
    UInt32 m_islandId;
    UInt32 m_colorId;
    bool m_sleeping;

    SPhysicsTraceBodyEntry( void )
        : m_bodyIndex( 0U )
        , m_shapeId( 0ULL )
        , m_islandId( 0U )
        , m_colorId( 0U )
        , m_sleeping( false )
    {
        m_pos[ 0 ] = m_pos[ 1 ] = m_pos[ 2 ] = 0.0f;
        m_quat[ 0 ] = m_quat[ 1 ] = m_quat[ 2 ] = 0.0f; m_quat[ 3 ] = 1.0f;
        m_linVel[ 0 ] = m_linVel[ 1 ] = m_linVel[ 2 ] = 0.0f;
        m_angVel[ 0 ] = m_angVel[ 1 ] = m_angVel[ 2 ] = 0.0f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: serializable contact manifold entry in a binary trace frame
struct SPhysicsTraceContactEntry
{
    UInt32 m_bodyA;
    UInt32 m_bodyB;
    Float32 m_point[ 3 ];
    Float32 m_normal[ 3 ];
    Float32 m_normalImpulse;
    Float32 m_tangentImpulse;

    SPhysicsTraceContactEntry( void )
        : m_bodyA( 0U )
        , m_bodyB( 0U )
        , m_normalImpulse( 0.0f )
        , m_tangentImpulse( 0.0f )
    {
        m_point[ 0 ] = m_point[ 1 ] = m_point[ 2 ] = 0.0f;
        m_normal[ 0 ] = 0.0f; m_normal[ 1 ] = 1.0f; m_normal[ 2 ] = 0.0f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: serializable joint entry in a binary trace frame
struct SPhysicsTraceJointEntry
{
    UInt32 m_jointIndex;
    UInt32 m_jointType;
    bool m_broken;
    Float32 m_reactionForce;
    Float32 m_reactionTorque;

    SPhysicsTraceJointEntry( void )
        : m_jointIndex( 0U )
        , m_jointType( 0U )
        , m_broken( false )
        , m_reactionForce( 0.0f )
        , m_reactionTorque( 0.0f )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: serializable fracture cluster split entry in a binary trace frame
struct SPhysicsTraceSplitEntry
{
    UInt32 m_sourceClusterId;
    UInt32 m_newClusterId;
    Float32 m_peakStrain;
    UInt32 m_chunkCount;

    SPhysicsTraceSplitEntry( void )
        : m_sourceClusterId( 0U )
        , m_newClusterId( 0U )
        , m_peakStrain( 0.0f )
        , m_chunkCount( 0U )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: serializable debug draw line segment in a binary trace frame
struct SPhysicsTraceDebugLine
{
    Float32 m_start[ 3 ];
    Float32 m_end[ 3 ];
    UInt32 m_rgba;

    SPhysicsTraceDebugLine( void )
        : m_rgba( 0xFFFFFFFFU )
    {
        m_start[ 0 ] = m_start[ 1 ] = m_start[ 2 ] = 0.0f;
        m_end[ 0 ] = m_end[ 1 ] = m_end[ 2 ] = 0.0f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: complete serializable diagnostic trace frame (design §27.2)
struct SPhysicsTraceFrame
{
    UInt64 m_stepIndex;
    Float64 m_simTime;
    Float32 m_dt;
    UInt32 m_worldKindId;
    UInt32 m_sectionMask;

    GUCEF::vector< SPhysicsTraceShapeEntry > m_shapes;
    GUCEF::vector< SPhysicsTraceBodyEntry > m_bodies;
    GUCEF::vector< SPhysicsTraceContactEntry > m_contacts;
    GUCEF::vector< SPhysicsTraceContactEntry > m_forceReports;
    GUCEF::vector< SPhysicsTraceJointEntry > m_joints;
    GUCEF::vector< Float32 > m_deformableVertices;
    GUCEF::vector< SPhysicsTraceSplitEntry > m_splits;
    GUCEF::vector< SPhysicsTraceDebugLine > m_debugLines;

    SPhysicsTraceFrame( void )
        : m_stepIndex( 0ULL )
        , m_simTime( 0.0 )
        , m_dt( 1.0f / 60.0f )
        , m_worldKindId( 0U )
        , m_sectionMask( PHYSICSTRACE_ALL )
        , m_shapes()
        , m_bodies()
        , m_contacts()
        , m_forceReports()
        , m_joints()
        , m_deformableVertices()
        , m_splits()
        , m_debugLines()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  PVD / Chaos-VD-style versioned little-endian binary trace recorder using
 *  CORE::CBinaryWireWriter / CBinaryWireReader with shape deduplication and
 *  flag-gated per-frame sections (design §27.2).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsFrameRecorder
{
    public:

    static const UInt32 TraceMagic = 0x44565047U; /* "GPVD" */
    static const UInt32 FormatVersion = 1U;

    CPhysicsFrameRecorder( void );
    ~CPhysicsFrameRecorder();

    void Reset( void );
    void SetSectionMask( UInt32 mask ) { m_sectionMask = mask; }
    UInt32 GetSectionMask( void ) const { return m_sectionMask; }

    bool WriteFrame( const SPhysicsTraceFrame& frame, CORE::CDynamicBuffer& outBuffer );
    bool WriteFrameToAccess( const SPhysicsTraceFrame& frame, CORE::CIOAccess& access );

    static bool ReadFrame( const CORE::CDynamicBuffer& buffer, UInt32& inOutOffset, SPhysicsTraceFrame& outFrame );
    static bool ReadAllFramesFromAccess( CORE::CIOAccess& access, GUCEF::vector< SPhysicsTraceFrame >& outFrames );

    private:

    bool HasRecordedShape( UInt64 shapeId ) const;

    UInt32 m_sectionMask;
    GUCEF::vector< UInt64 > m_recordedShapeIds;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSFRAMERECORDER_H ? */
