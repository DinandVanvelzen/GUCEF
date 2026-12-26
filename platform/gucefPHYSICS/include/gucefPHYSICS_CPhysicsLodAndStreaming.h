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

#ifndef GUCEF_PHYSICS_CPHYSICSLODANDSTREAMING_H
#define GUCEF_PHYSICS_CPHYSICSLODANDSTREAMING_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PHYSICS_CPHYSICSFRAMERECORDER_H
#include "gucefPHYSICS_CPhysicsFrameRecorder.h"
#define GUCEF_PHYSICS_CPHYSICSFRAMERECORDER_H
#endif /* GUCEF_PHYSICS_CPHYSICSFRAMERECORDER_H ? */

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

enum EPhysicsLodTier
{
    PHYSICS_LOD_FULL      = 0 ,
    PHYSICS_LOD_REDUCED   = 1 ,
    PHYSICS_LOD_KINEMATIC = 2 ,
    PHYSICS_LOD_FROZEN    = 3
};

// GUCEF_STRUCT_JUSTIFIED: POD double-precision 3D world position vector for large-world origin rebasing
struct SPhysicsLodVec3d
{
    Float64 x;
    Float64 y;
    Float64 z;

    SPhysicsLodVec3d( void )
        : x( 0.0 )
        , y( 0.0 )
        , z( 0.0 )
    {
    }

    SPhysicsLodVec3d( Float64 inX, Float64 inY, Float64 inZ )
        : x( inX )
        , y( inY )
        , z( inZ )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD single-precision 3D local position vector relative to the floating origin
struct SPhysicsLodVec3f
{
    Float32 x;
    Float32 y;
    Float32 z;

    SPhysicsLodVec3f( void )
        : x( 0.0f )
        , y( 0.0f )
        , z( 0.0f )
    {
    }

    SPhysicsLodVec3f( Float32 inX, Float32 inY, Float32 inZ )
        : x( inX )
        , y( inY )
        , z( inZ )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD distance thresholds and hysteresis band for LOD tier transitions
struct SPhysicsLodThresholds
{
    Float64 fullMaxDist;
    Float64 reducedMaxDist;
    Float64 kinematicMaxDist;
    Float64 hysteresis;

    SPhysicsLodThresholds( void )
        : fullMaxDist( 50.0 )
        , reducedMaxDist( 150.0 )
        , kinematicMaxDist( 400.0 )
        , hysteresis( 5.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD cell load/unload notification emitted when streaming grid updates
struct SPhysicsStreamingCellEvent
{
    Int32 cellX;
    Int32 cellY;
    Int32 cellZ;
    bool loaded;

    SPhysicsStreamingCellEvent( void )
        : cellX( 0 )
        , cellY( 0 )
        , cellZ( 0 )
        , loaded( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD floating-origin rebase delta and updated world origin
struct SPhysicsOriginRebaseEvent
{
    SPhysicsLodVec3d shiftDelta;
    SPhysicsLodVec3d newOrigin;

    SPhysicsOriginRebaseEvent( void )
        : shiftDelta()
        , newOrigin()
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD batch evaluation result pairing body ID, LOD tier, and observer distance
struct SPhysicsLodBodyEval
{
    UInt32 bodyId;
    EPhysicsLodTier tier;
    Float64 distance;

    SPhysicsLodBodyEval( void )
        : bodyId( 0U )
        , tier( PHYSICS_LOD_FULL )
        , distance( 0.0 )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD filter specification for inspecting a recorded debugger frame
struct SDebuggerFilter
{
    bool filterByBody;
    UInt32 bodyIndex;
    bool includeBodies;
    bool includeContacts;
    bool includeJoints;
    bool includeSplits;
    bool includeDebugLines;

    SDebuggerFilter( void )
        : filterByBody( false )
        , bodyIndex( 0U )
        , includeBodies( true )
        , includeContacts( true )
        , includeJoints( true )
        , includeSplits( true )
        , includeDebugLines( true )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD per-body state difference summary between two trace frames
struct SDebuggerBodyDiff
{
    UInt32 bodyIndex;
    Float32 deltaPosMag;
    Float32 deltaVelMag;
    bool sleepStateChanged;

    SDebuggerBodyDiff( void )
        : bodyIndex( 0U )
        , deltaPosMag( 0.0f )
        , deltaVelMag( 0.0f )
        , sleepStateChanged( false )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD frame-to-frame comparison result for visual debugger inspection
struct SDebuggerFrameDiff
{
    UInt64 frameIndexA;
    UInt64 frameIndexB;
    GUCEF::vector< SDebuggerBodyDiff > bodyDiffs;
    Int32 contactCountDelta;
    Int32 splitCountDelta;
    Float32 maxBodyDisplacement;

    SDebuggerFrameDiff( void )
        : frameIndexA( 0ULL )
        , frameIndexB( 0ULL )
        , bodyDiffs()
        , contactCountDelta( 0 )
        , splitCountDelta( 0 )
        , maxBodyDisplacement( 0.0f )
    {
    }
};

// GUCEF_STRUCT_JUSTIFIED: POD aggregate statistics computed across a recorded trace timeline
struct SDebuggerTimelineStats
{
    UInt32 frameCount;
    Float64 totalDurationSec;
    UInt32 maxBodiesInFrame;
    UInt32 totalContacts;
    UInt32 totalSplits;
    UInt32 totalDebugLines;
    Float32 peakNormalImpulse;

    SDebuggerTimelineStats( void )
        : frameCount( 0U )
        , totalDurationSec( 0.0 )
        , maxBodiesInFrame( 0U )
        , totalContacts( 0U )
        , totalSplits( 0U )
        , totalDebugLines( 0U )
        , peakNormalImpulse( 0.0f )
    {
    }
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Manages distance-based physics LOD tiers with hysteresis, 3D streaming
 *  cell activation/deactivation around an observer, and double-precision
 *  floating-origin rebasing for large-world simulation precision.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsLodAndStreamingManager
{
    public:

    CPhysicsLodAndStreamingManager( void );
    ~CPhysicsLodAndStreamingManager();

    void Reset( void );

    void SetLodThresholds( const SPhysicsLodThresholds& thresholds );
    const SPhysicsLodThresholds& GetLodThresholds( void ) const;

    void SetStreamingCellSize( Float64 cellSize );
    void SetStreamingRadiusCells( Int32 radiusCells );
    void SetOriginRebaseThreshold( Float64 thresholdDistance );

    EPhysicsLodTier EvaluateBodyLod( UInt32 bodyId,
                                     const SPhysicsLodVec3d& bodyWorldPos,
                                     const SPhysicsLodVec3d& observerWorldPos );

    void EvaluateBodyLods( const GUCEF::vector< UInt32 >& bodyIds,
                           const GUCEF::vector< SPhysicsLodVec3d >& bodyPositions,
                           const SPhysicsLodVec3d& observerWorldPos,
                           GUCEF::vector< SPhysicsLodBodyEval >& outResults );

    void UpdateStreamingCells( const SPhysicsLodVec3d& observerWorldPos,
                               GUCEF::vector< SPhysicsStreamingCellEvent >& outEvents );

    UInt32 GetActiveCellCount( void ) const;
    bool IsCellActive( Int32 cellX, Int32 cellY, Int32 cellZ ) const;

    bool UpdateFloatingOrigin( const SPhysicsLodVec3d& observerWorldPos,
                               SPhysicsOriginRebaseEvent& outEvent );

    SPhysicsLodVec3d GetWorldOrigin( void ) const;
    SPhysicsLodVec3f WorldToLocalF32( const SPhysicsLodVec3d& worldPos ) const;
    SPhysicsLodVec3d LocalF32ToWorld( const SPhysicsLodVec3f& localPos ) const;

    private:

    // GUCEF_STRUCT_JUSTIFIED: internal per-body hysteresis state entry
    struct SBodyLodState
    {
        UInt32 bodyId;
        EPhysicsLodTier tier;

        SBodyLodState( void )
            : bodyId( 0U )
            , tier( PHYSICS_LOD_FULL )
        {
        }
    };

    // GUCEF_STRUCT_JUSTIFIED: internal 3D integer cell coordinate entry
    struct SStreamingCellCoord
    {
        Int32 cellX;
        Int32 cellY;
        Int32 cellZ;

        SStreamingCellCoord( void )
            : cellX( 0 )
            , cellY( 0 )
            , cellZ( 0 )
        {
        }
    };

    Float64 GetTierMaxDist( EPhysicsLodTier tier ) const;
    Int32 FindBodyStateIndex( UInt32 bodyId ) const;
    Int32 FindActiveCellIndex( Int32 cellX, Int32 cellY, Int32 cellZ ) const;

    SPhysicsLodThresholds m_thresholds;
    Float64 m_cellSize;
    Int32 m_streamingRadiusCells;
    Float64 m_rebaseThreshold;
    SPhysicsLodVec3d m_worldOrigin;

    GUCEF::vector< SBodyLodState > m_bodyStates;
    GUCEF::vector< SStreamingCellCoord > m_activeCells;
};

/**
 *  Offline/live playback and inspection session consuming frames recorded by
 *  CPhysicsFrameRecorder, providing timeline seeking, filtering, frame diffing,
 *  and aggregate diagnostic statistics.
 */
class GUCEF_PHYSICS_PUBLIC_CPP CPhysicsVisualDebuggerSession
{
    public:

    CPhysicsVisualDebuggerSession( void );
    ~CPhysicsVisualDebuggerSession();

    void Clear( void );

    bool LoadFromBuffer( const CORE::CDynamicBuffer& buffer );
    bool LoadFromAccess( CORE::CIOAccess& access );
    void AppendFrame( const SPhysicsTraceFrame& frame );

    UInt32 GetFrameCount( void ) const;
    bool SeekFrame( UInt32 frameIndex );
    bool SeekTime( Float64 simTime );
    UInt32 GetCurrentFrameIndex( void ) const;

    void Play( void );
    void Pause( void );
    bool IsPlaying( void ) const;
    void SetPlaybackRate( Float64 rate );
    Float64 GetPlaybackRate( void ) const;

    bool StepForward( void );
    bool StepBackward( void );
    void AdvancePlayback( Float64 wallDt );

    const SPhysicsTraceFrame* GetCurrentFrame( void ) const;
    const SPhysicsTraceFrame* GetFrame( UInt32 frameIndex ) const;

    bool GetFilteredCurrentFrame( const SDebuggerFilter& filter,
                                  SPhysicsTraceFrame& outFiltered ) const;

    bool DiffFrames( UInt32 frameIndexA,
                     UInt32 frameIndexB,
                     SDebuggerFrameDiff& outDiff ) const;

    void ComputeStats( SDebuggerTimelineStats& outStats ) const;

    private:

    UInt32 FindFrameIndexForTime( Float64 simTime ) const;

    GUCEF::vector< SPhysicsTraceFrame > m_frames;
    UInt32 m_currentFrameIndex;
    bool m_playing;
    Float64 m_playbackRate;
    Float64 m_playbackTime;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PHYSICS_CPHYSICSLODANDSTREAMING_H ? */
