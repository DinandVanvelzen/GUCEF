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

#ifndef GUCEF_PHYSICS_CPHYSICSCACHE_H
#define GUCEF_PHYSICS_CPHYSICSCACHE_H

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

// GUCEF_STRUCT_JUSTIFIED: keyframed rigid body pose in a baked physics cache
struct SPhysicsCacheBodyPose
{
    UInt32 m_bodyIndex;
    Float32 m_pos[ 3 ];
    Float32 m_quat[ 4 ]; /* x, y, z, w */
    Float32 m_linVel[ 3 ];
    bool m_active;

    SPhysicsCacheBodyPose( void )
        : m_bodyIndex( 0U )
        , m_active( true )
    {
        m_pos[ 0 ] = m_pos[ 1 ] = m_pos[ 2 ] = 0.0f;
        m_quat[ 0 ] = m_quat[ 1 ] = m_quat[ 2 ] = 0.0f; m_quat[ 3 ] = 1.0f;
        m_linVel[ 0 ] = m_linVel[ 1 ] = m_linVel[ 2 ] = 0.0f;
    }
};

// GUCEF_STRUCT_JUSTIFIED: timestamped fracture cluster split event in a baked physics cache
struct SPhysicsCacheSplitEvent
{
    Float32 m_timestamp;
    UInt32 m_sourceClusterId;
    UInt32 m_newClusterId;
    GUCEF::vector< UInt32 > m_chunkIndices;

    SPhysicsCacheSplitEvent( void )
        : m_timestamp( 0.0f )
        , m_sourceClusterId( 0U )
        , m_newClusterId( 0U )
        , m_chunkIndices()
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: one baked physics cache keyframe
struct SPhysicsCacheFrame
{
    Float32 m_timeSeconds;
    GUCEF::vector< SPhysicsCacheBodyPose > m_poses;
    GUCEF::vector< Float32 > m_deformableVertices;

    SPhysicsCacheFrame( void )
        : m_timeSeconds( 0.0f )
        , m_poses()
        , m_deformableVertices()
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Deterministic offline bake and seekable playback container with exact
 *  keyframe lookup, Lerp/Slerp interpolation, fracture split timeline, and
 *  versioned little-endian binary wire serialization (design §27.3).
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsCache
{
    public:

    static const UInt32 CacheMagic = 0x43485047U; /* "GPHC" */
    static const UInt32 FormatVersion = 1U;

    CPhysicsCache( void );
    ~CPhysicsCache();

    void BeginRecord( void );
    void CaptureFrame( const SPhysicsCacheFrame& frame );
    void RecordSplitEvent( const SPhysicsCacheSplitEvent& splitEvent );
    void EndRecord( void );

    bool SaveToBuffer( CORE::CDynamicBuffer& outBuffer ) const;
    bool SaveToAccess( CORE::CIOAccess& access ) const;

    bool LoadFromBuffer( const CORE::CDynamicBuffer& buffer );
    bool LoadFromAccess( CORE::CIOAccess& access );

    bool EvaluateFrame( Float32 timeSeconds,
                        GUCEF::vector< SPhysicsCacheBodyPose >& outPoses,
                        GUCEF::vector< SPhysicsCacheSplitEvent >& outSplitEvents,
                        bool interpolate = true ) const;

    UInt32 GetFrameCount( void ) const { return static_cast< UInt32 >( m_frames.size() ); }
    Float32 GetDurationSeconds( void ) const;

    private:

    bool m_recording;
    GUCEF::vector< SPhysicsCacheFrame > m_frames;
    GUCEF::vector< SPhysicsCacheSplitEvent > m_splitEvents;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSCACHE_H ? */
