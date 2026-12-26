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

#include "gucefPHYSICS_CPhysicsLodAndStreaming.h"

#include <cmath>

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PHYSICS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static Float64
LodMaxF64( Float64 a, Float64 b )
{
    return ( a > b ) ? a : b;
}

static Float32
LodMaxF32( Float32 a, Float32 b )
{
    return ( a > b ) ? a : b;
}

static Int32
LodAbsI32( Int32 v )
{
    return ( v < 0 ) ? -v : v;
}

static Float64
ComputeDist3d( const SPhysicsLodVec3d& a, const SPhysicsLodVec3d& b )
{
    const Float64 dx = a.x - b.x;
    const Float64 dy = a.y - b.y;
    const Float64 dz = a.z - b.z;
    return std::sqrt( dx * dx + dy * dy + dz * dz );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPhysicsLodAndStreamingManager                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsLodAndStreamingManager::CPhysicsLodAndStreamingManager( void )
    : m_thresholds()
    , m_cellSize( 100.0 )
    , m_streamingRadiusCells( 2 )
    , m_rebaseThreshold( 1000.0 )
    , m_worldOrigin()
    , m_bodyStates()
    , m_activeCells()
{
}

CPhysicsLodAndStreamingManager::~CPhysicsLodAndStreamingManager()
{
}

void
CPhysicsLodAndStreamingManager::Reset( void )
{
    m_worldOrigin = SPhysicsLodVec3d( 0.0, 0.0, 0.0 );
    m_bodyStates.clear();
    m_activeCells.clear();
}

void
CPhysicsLodAndStreamingManager::SetLodThresholds( const SPhysicsLodThresholds& thresholds )
{
    m_thresholds = thresholds;
}

const SPhysicsLodThresholds&
CPhysicsLodAndStreamingManager::GetLodThresholds( void ) const
{
    return m_thresholds;
}

void
CPhysicsLodAndStreamingManager::SetStreamingCellSize( Float64 cellSize )
{
    if ( cellSize > 1e-12 )
    {
        m_cellSize = cellSize;
    }
}

void
CPhysicsLodAndStreamingManager::SetStreamingRadiusCells( Int32 radiusCells )
{
    m_streamingRadiusCells = ( radiusCells >= 0 ) ? radiusCells : 0;
}

void
CPhysicsLodAndStreamingManager::SetOriginRebaseThreshold( Float64 thresholdDistance )
{
    m_rebaseThreshold = ( thresholdDistance > 0.0 ) ? thresholdDistance : 0.0;
}

EPhysicsLodTier
CPhysicsLodAndStreamingManager::EvaluateBodyLod( UInt32 bodyId,
                                                 const SPhysicsLodVec3d& bodyWorldPos,
                                                 const SPhysicsLodVec3d& observerWorldPos )
{
    const Float64 dist = ComputeDist3d( bodyWorldPos, observerWorldPos );
    const Int32 stateIdx = FindBodyStateIndex( bodyId );

    if ( stateIdx < 0 )
    {
        EPhysicsLodTier initialTier = PHYSICS_LOD_FROZEN;
        if ( dist <= m_thresholds.fullMaxDist )
        {
            initialTier = PHYSICS_LOD_FULL;
        }
        else if ( dist <= m_thresholds.reducedMaxDist )
        {
            initialTier = PHYSICS_LOD_REDUCED;
        }
        else if ( dist <= m_thresholds.kinematicMaxDist )
        {
            initialTier = PHYSICS_LOD_KINEMATIC;
        }

        SBodyLodState newState;
        newState.bodyId = bodyId;
        newState.tier = initialTier;
        m_bodyStates.push_back( newState );
        return initialTier;
    }

    const Float64 h = LodMaxF64( 0.0, m_thresholds.hysteresis );
    EPhysicsLodTier tier = m_bodyStates[ static_cast< size_t >( stateIdx ) ].tier;
    const EPhysicsLodTier prevTier = tier;

    while ( tier < PHYSICS_LOD_FROZEN )
    {
        const Float64 exitDist = GetTierMaxDist( tier ) + h;
        if ( dist > exitDist )
        {
            tier = static_cast< EPhysicsLodTier >( static_cast< Int32 >( tier ) + 1 );
        }
        else
        {
            break;
        }
    }

    if ( tier == prevTier )
    {
        while ( tier > PHYSICS_LOD_FULL )
        {
            const EPhysicsLodTier innerTier = static_cast< EPhysicsLodTier >( static_cast< Int32 >( tier ) - 1 );
            const Float64 enterDist = LodMaxF64( 0.0, GetTierMaxDist( innerTier ) - h );
            if ( dist <= enterDist )
            {
                tier = innerTier;
            }
            else
            {
                break;
            }
        }
    }

    m_bodyStates[ static_cast< size_t >( stateIdx ) ].tier = tier;
    return tier;
}

void
CPhysicsLodAndStreamingManager::EvaluateBodyLods( const GUCEF::vector< UInt32 >& bodyIds,
                                                  const GUCEF::vector< SPhysicsLodVec3d >& bodyPositions,
                                                  const SPhysicsLodVec3d& observerWorldPos,
                                                  GUCEF::vector< SPhysicsLodBodyEval >& outResults )
{
    outResults.clear();

    const size_t count = ( bodyIds.size() < bodyPositions.size() ) ? bodyIds.size() : bodyPositions.size();
    outResults.reserve( count );

    for ( size_t i = 0; i < count; ++i )
    {
        SPhysicsLodBodyEval eval;
        eval.bodyId = bodyIds[ i ];
        eval.distance = ComputeDist3d( bodyPositions[ i ], observerWorldPos );
        eval.tier = EvaluateBodyLod( bodyIds[ i ], bodyPositions[ i ], observerWorldPos );
        outResults.push_back( eval );
    }
}

void
CPhysicsLodAndStreamingManager::UpdateStreamingCells( const SPhysicsLodVec3d& observerWorldPos,
                                                      GUCEF::vector< SPhysicsStreamingCellEvent >& outEvents )
{
    outEvents.clear();

    if ( m_cellSize <= 1e-12 )
    {
        return;
    }

    const Int32 obsX = static_cast< Int32 >( std::floor( observerWorldPos.x / m_cellSize ) );
    const Int32 obsY = static_cast< Int32 >( std::floor( observerWorldPos.y / m_cellSize ) );
    const Int32 obsZ = static_cast< Int32 >( std::floor( observerWorldPos.z / m_cellSize ) );
    const Int32 r = m_streamingRadiusCells;

    /* Unload cells outside the active streaming neighborhood */
    size_t writeIdx = 0;
    for ( size_t readIdx = 0; readIdx < m_activeCells.size(); ++readIdx )
    {
        const SStreamingCellCoord& cell = m_activeCells[ readIdx ];
        const bool inRange = ( LodAbsI32( cell.cellX - obsX ) <= r ) &&
                             ( LodAbsI32( cell.cellY - obsY ) <= r ) &&
                             ( LodAbsI32( cell.cellZ - obsZ ) <= r );
        if ( inRange )
        {
            if ( writeIdx != readIdx )
            {
                m_activeCells[ writeIdx ] = cell;
            }
            ++writeIdx;
        }
        else
        {
            SPhysicsStreamingCellEvent evt;
            evt.cellX = cell.cellX;
            evt.cellY = cell.cellY;
            evt.cellZ = cell.cellZ;
            evt.loaded = false;
            outEvents.push_back( evt );
        }
    }
    if ( writeIdx < m_activeCells.size() )
    {
        m_activeCells.resize( writeIdx );
    }

    /* Load newly entered cells in deterministic coordinate order */
    for ( Int32 cz = obsZ - r; cz <= obsZ + r; ++cz )
    {
        for ( Int32 cy = obsY - r; cy <= obsY + r; ++cy )
        {
            for ( Int32 cx = obsX - r; cx <= obsX + r; ++cx )
            {
                if ( FindActiveCellIndex( cx, cy, cz ) < 0 )
                {
                    SStreamingCellCoord coord;
                    coord.cellX = cx;
                    coord.cellY = cy;
                    coord.cellZ = cz;
                    m_activeCells.push_back( coord );

                    SPhysicsStreamingCellEvent evt;
                    evt.cellX = cx;
                    evt.cellY = cy;
                    evt.cellZ = cz;
                    evt.loaded = true;
                    outEvents.push_back( evt );
                }
            }
        }
    }
}

UInt32
CPhysicsLodAndStreamingManager::GetActiveCellCount( void ) const
{
    return static_cast< UInt32 >( m_activeCells.size() );
}

bool
CPhysicsLodAndStreamingManager::IsCellActive( Int32 cellX, Int32 cellY, Int32 cellZ ) const
{
    return FindActiveCellIndex( cellX, cellY, cellZ ) >= 0;
}

bool
CPhysicsLodAndStreamingManager::UpdateFloatingOrigin( const SPhysicsLodVec3d& observerWorldPos,
                                                      SPhysicsOriginRebaseEvent& outEvent )
{
    outEvent.shiftDelta = SPhysicsLodVec3d( 0.0, 0.0, 0.0 );
    outEvent.newOrigin = m_worldOrigin;

    if ( m_rebaseThreshold <= 0.0 )
    {
        return false;
    }

    const Float64 dx = observerWorldPos.x - m_worldOrigin.x;
    const Float64 dy = observerWorldPos.y - m_worldOrigin.y;
    const Float64 dz = observerWorldPos.z - m_worldOrigin.z;
    const Float64 distSq = dx * dx + dy * dy + dz * dz;

    if ( distSq >= m_rebaseThreshold * m_rebaseThreshold )
    {
        outEvent.shiftDelta = SPhysicsLodVec3d( dx, dy, dz );
        m_worldOrigin.x += dx;
        m_worldOrigin.y += dy;
        m_worldOrigin.z += dz;
        outEvent.newOrigin = m_worldOrigin;
        return true;
    }

    return false;
}

SPhysicsLodVec3d
CPhysicsLodAndStreamingManager::GetWorldOrigin( void ) const
{
    return m_worldOrigin;
}

SPhysicsLodVec3f
CPhysicsLodAndStreamingManager::WorldToLocalF32( const SPhysicsLodVec3d& worldPos ) const
{
    return SPhysicsLodVec3f(
        static_cast< Float32 >( worldPos.x - m_worldOrigin.x ),
        static_cast< Float32 >( worldPos.y - m_worldOrigin.y ),
        static_cast< Float32 >( worldPos.z - m_worldOrigin.z ) );
}

SPhysicsLodVec3d
CPhysicsLodAndStreamingManager::LocalF32ToWorld( const SPhysicsLodVec3f& localPos ) const
{
    return SPhysicsLodVec3d(
        m_worldOrigin.x + static_cast< Float64 >( localPos.x ),
        m_worldOrigin.y + static_cast< Float64 >( localPos.y ),
        m_worldOrigin.z + static_cast< Float64 >( localPos.z ) );
}

Float64
CPhysicsLodAndStreamingManager::GetTierMaxDist( EPhysicsLodTier tier ) const
{
    switch ( tier )
    {
        case PHYSICS_LOD_FULL:
            return m_thresholds.fullMaxDist;
        case PHYSICS_LOD_REDUCED:
            return m_thresholds.reducedMaxDist;
        case PHYSICS_LOD_KINEMATIC:
            return m_thresholds.kinematicMaxDist;
        default:
            return m_thresholds.kinematicMaxDist;
    }
}

Int32
CPhysicsLodAndStreamingManager::FindBodyStateIndex( UInt32 bodyId ) const
{
    for ( size_t i = 0; i < m_bodyStates.size(); ++i )
    {
        if ( m_bodyStates[ i ].bodyId == bodyId )
        {
            return static_cast< Int32 >( i );
        }
    }
    return -1;
}

Int32
CPhysicsLodAndStreamingManager::FindActiveCellIndex( Int32 cellX, Int32 cellY, Int32 cellZ ) const
{
    for ( size_t i = 0; i < m_activeCells.size(); ++i )
    {
        if ( m_activeCells[ i ].cellX == cellX &&
             m_activeCells[ i ].cellY == cellY &&
             m_activeCells[ i ].cellZ == cellZ )
        {
            return static_cast< Int32 >( i );
        }
    }
    return -1;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CPhysicsVisualDebuggerSession                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

CPhysicsVisualDebuggerSession::CPhysicsVisualDebuggerSession( void )
    : m_frames()
    , m_currentFrameIndex( 0U )
    , m_playing( false )
    , m_playbackRate( 1.0 )
    , m_playbackTime( 0.0 )
{
}

CPhysicsVisualDebuggerSession::~CPhysicsVisualDebuggerSession()
{
}

void
CPhysicsVisualDebuggerSession::Clear( void )
{
    m_frames.clear();
    m_currentFrameIndex = 0U;
    m_playing = false;
    m_playbackRate = 1.0;
    m_playbackTime = 0.0;
}

bool
CPhysicsVisualDebuggerSession::LoadFromBuffer( const CORE::CDynamicBuffer& buffer )
{
    Clear();

    const UInt32 totalSize = buffer.GetDataSize();
    UInt32 offset = 0U;

    while ( offset < totalSize )
    {
        const UInt32 prevOffset = offset;
        SPhysicsTraceFrame frame;
        if ( !CPhysicsFrameRecorder::ReadFrame( buffer, offset, frame ) )
        {
            return false;
        }
        if ( offset <= prevOffset )
        {
            return false;
        }
        m_frames.push_back( frame );
    }

    if ( m_frames.empty() )
    {
        return false;
    }

    m_currentFrameIndex = 0U;
    m_playbackTime = m_frames[ 0 ].m_simTime;
    return true;
}

bool
CPhysicsVisualDebuggerSession::LoadFromAccess( CORE::CIOAccess& access )
{
    Clear();

    if ( !CPhysicsFrameRecorder::ReadAllFramesFromAccess( access, m_frames ) )
    {
        m_frames.clear();
        return false;
    }

    if ( m_frames.empty() )
    {
        return false;
    }

    m_currentFrameIndex = 0U;
    m_playbackTime = m_frames[ 0 ].m_simTime;
    return true;
}

void
CPhysicsVisualDebuggerSession::AppendFrame( const SPhysicsTraceFrame& frame )
{
    const bool wasEmpty = m_frames.empty();
    m_frames.push_back( frame );
    if ( wasEmpty )
    {
        m_currentFrameIndex = 0U;
        m_playbackTime = frame.m_simTime;
    }
}

UInt32
CPhysicsVisualDebuggerSession::GetFrameCount( void ) const
{
    return static_cast< UInt32 >( m_frames.size() );
}

bool
CPhysicsVisualDebuggerSession::SeekFrame( UInt32 frameIndex )
{
    if ( frameIndex >= static_cast< UInt32 >( m_frames.size() ) )
    {
        return false;
    }

    m_currentFrameIndex = frameIndex;
    m_playbackTime = m_frames[ frameIndex ].m_simTime;
    return true;
}

bool
CPhysicsVisualDebuggerSession::SeekTime( Float64 simTime )
{
    if ( m_frames.empty() )
    {
        return false;
    }

    const Float64 firstTime = m_frames[ 0 ].m_simTime;
    const Float64 lastTime = m_frames[ m_frames.size() - 1U ].m_simTime;

    if ( simTime < firstTime )
    {
        m_playbackTime = firstTime;
    }
    else if ( simTime > lastTime )
    {
        m_playbackTime = lastTime;
    }
    else
    {
        m_playbackTime = simTime;
    }

    m_currentFrameIndex = FindFrameIndexForTime( m_playbackTime );
    return true;
}

UInt32
CPhysicsVisualDebuggerSession::GetCurrentFrameIndex( void ) const
{
    return m_currentFrameIndex;
}

void
CPhysicsVisualDebuggerSession::Play( void )
{
    m_playing = true;
}

void
CPhysicsVisualDebuggerSession::Pause( void )
{
    m_playing = false;
}

bool
CPhysicsVisualDebuggerSession::IsPlaying( void ) const
{
    return m_playing;
}

void
CPhysicsVisualDebuggerSession::SetPlaybackRate( Float64 rate )
{
    m_playbackRate = rate;
}

Float64
CPhysicsVisualDebuggerSession::GetPlaybackRate( void ) const
{
    return m_playbackRate;
}

bool
CPhysicsVisualDebuggerSession::StepForward( void )
{
    if ( m_frames.empty() || m_currentFrameIndex + 1U >= static_cast< UInt32 >( m_frames.size() ) )
    {
        return false;
    }

    ++m_currentFrameIndex;
    m_playbackTime = m_frames[ m_currentFrameIndex ].m_simTime;
    return true;
}

bool
CPhysicsVisualDebuggerSession::StepBackward( void )
{
    if ( m_frames.empty() || m_currentFrameIndex == 0U )
    {
        return false;
    }

    --m_currentFrameIndex;
    m_playbackTime = m_frames[ m_currentFrameIndex ].m_simTime;
    return true;
}

void
CPhysicsVisualDebuggerSession::AdvancePlayback( Float64 wallDt )
{
    if ( !m_playing || m_frames.empty() || wallDt <= 0.0 )
    {
        return;
    }

    const Float64 firstTime = m_frames[ 0 ].m_simTime;
    const Float64 lastTime = m_frames[ m_frames.size() - 1U ].m_simTime;

    m_playbackTime += wallDt * m_playbackRate;

    if ( m_playbackTime >= lastTime )
    {
        m_playbackTime = lastTime;
        m_currentFrameIndex = static_cast< UInt32 >( m_frames.size() - 1U );
        if ( m_playbackRate > 0.0 )
        {
            m_playing = false;
        }
        return;
    }

    if ( m_playbackTime <= firstTime )
    {
        m_playbackTime = firstTime;
        m_currentFrameIndex = 0U;
        if ( m_playbackRate < 0.0 )
        {
            m_playing = false;
        }
        return;
    }

    m_currentFrameIndex = FindFrameIndexForTime( m_playbackTime );
}

const SPhysicsTraceFrame*
CPhysicsVisualDebuggerSession::GetCurrentFrame( void ) const
{
    if ( m_frames.empty() || m_currentFrameIndex >= static_cast< UInt32 >( m_frames.size() ) )
    {
        return GUCEF_NULL;
    }

    return &m_frames[ m_currentFrameIndex ];
}

const SPhysicsTraceFrame*
CPhysicsVisualDebuggerSession::GetFrame( UInt32 frameIndex ) const
{
    if ( frameIndex >= static_cast< UInt32 >( m_frames.size() ) )
    {
        return GUCEF_NULL;
    }

    return &m_frames[ frameIndex ];
}

bool
CPhysicsVisualDebuggerSession::GetFilteredCurrentFrame( const SDebuggerFilter& filter,
                                                        SPhysicsTraceFrame& outFiltered ) const
{
    const SPhysicsTraceFrame* src = GetCurrentFrame();
    if ( src == GUCEF_NULL )
    {
        return false;
    }

    outFiltered = SPhysicsTraceFrame();
    outFiltered.m_stepIndex = src->m_stepIndex;
    outFiltered.m_simTime = src->m_simTime;
    outFiltered.m_dt = src->m_dt;
    outFiltered.m_worldKindId = src->m_worldKindId;
    outFiltered.m_sectionMask = src->m_sectionMask;

    if ( filter.includeBodies )
    {
        for ( size_t i = 0; i < src->m_bodies.size(); ++i )
        {
            const SPhysicsTraceBodyEntry& b = src->m_bodies[ i ];
            if ( !filter.filterByBody || b.m_bodyIndex == filter.bodyIndex )
            {
                outFiltered.m_bodies.push_back( b );
            }
        }

        if ( !filter.filterByBody )
        {
            outFiltered.m_shapes = src->m_shapes;
        }
        else
        {
            for ( size_t i = 0; i < src->m_shapes.size(); ++i )
            {
                const SPhysicsTraceShapeEntry& sh = src->m_shapes[ i ];
                bool used = false;
                for ( size_t j = 0; j < outFiltered.m_bodies.size(); ++j )
                {
                    if ( outFiltered.m_bodies[ j ].m_shapeId == sh.m_shapeId )
                    {
                        used = true;
                        break;
                    }
                }
                if ( used )
                {
                    outFiltered.m_shapes.push_back( sh );
                }
            }
        }
    }

    if ( filter.includeContacts )
    {
        for ( size_t i = 0; i < src->m_contacts.size(); ++i )
        {
            const SPhysicsTraceContactEntry& c = src->m_contacts[ i ];
            if ( !filter.filterByBody || c.m_bodyA == filter.bodyIndex || c.m_bodyB == filter.bodyIndex )
            {
                outFiltered.m_contacts.push_back( c );
            }
        }

        for ( size_t i = 0; i < src->m_forceReports.size(); ++i )
        {
            const SPhysicsTraceContactEntry& c = src->m_forceReports[ i ];
            if ( !filter.filterByBody || c.m_bodyA == filter.bodyIndex || c.m_bodyB == filter.bodyIndex )
            {
                outFiltered.m_forceReports.push_back( c );
            }
        }
    }

    if ( filter.includeJoints )
    {
        outFiltered.m_joints = src->m_joints;
    }

    if ( filter.includeSplits )
    {
        outFiltered.m_splits = src->m_splits;
    }

    if ( filter.includeDebugLines )
    {
        outFiltered.m_debugLines = src->m_debugLines;
    }

    return true;
}

bool
CPhysicsVisualDebuggerSession::DiffFrames( UInt32 frameIndexA,
                                           UInt32 frameIndexB,
                                           SDebuggerFrameDiff& outDiff ) const
{
    if ( frameIndexA >= static_cast< UInt32 >( m_frames.size() ) ||
         frameIndexB >= static_cast< UInt32 >( m_frames.size() ) )
    {
        return false;
    }

    const SPhysicsTraceFrame& frameA = m_frames[ frameIndexA ];
    const SPhysicsTraceFrame& frameB = m_frames[ frameIndexB ];

    outDiff = SDebuggerFrameDiff();
    outDiff.frameIndexA = frameA.m_stepIndex;
    outDiff.frameIndexB = frameB.m_stepIndex;
    outDiff.contactCountDelta = static_cast< Int32 >( frameB.m_contacts.size() ) - static_cast< Int32 >( frameA.m_contacts.size() );
    outDiff.splitCountDelta = static_cast< Int32 >( frameB.m_splits.size() ) - static_cast< Int32 >( frameA.m_splits.size() );
    outDiff.maxBodyDisplacement = 0.0f;

    for ( size_t i = 0; i < frameA.m_bodies.size(); ++i )
    {
        const SPhysicsTraceBodyEntry& bodyA = frameA.m_bodies[ i ];
        for ( size_t j = 0; j < frameB.m_bodies.size(); ++j )
        {
            const SPhysicsTraceBodyEntry& bodyB = frameB.m_bodies[ j ];
            if ( bodyA.m_bodyIndex == bodyB.m_bodyIndex )
            {
                const Float32 dx = bodyB.m_pos[ 0 ] - bodyA.m_pos[ 0 ];
                const Float32 dy = bodyB.m_pos[ 1 ] - bodyA.m_pos[ 1 ];
                const Float32 dz = bodyB.m_pos[ 2 ] - bodyA.m_pos[ 2 ];
                const Float32 dvx = bodyB.m_linVel[ 0 ] - bodyA.m_linVel[ 0 ];
                const Float32 dvy = bodyB.m_linVel[ 1 ] - bodyA.m_linVel[ 1 ];
                const Float32 dvz = bodyB.m_linVel[ 2 ] - bodyA.m_linVel[ 2 ];

                SDebuggerBodyDiff bd;
                bd.bodyIndex = bodyA.m_bodyIndex;
                bd.deltaPosMag = static_cast< Float32 >( std::sqrt( dx * dx + dy * dy + dz * dz ) );
                bd.deltaVelMag = static_cast< Float32 >( std::sqrt( dvx * dvx + dvy * dvy + dvz * dvz ) );
                bd.sleepStateChanged = ( bodyA.m_sleeping != bodyB.m_sleeping );

                outDiff.maxBodyDisplacement = LodMaxF32( outDiff.maxBodyDisplacement, bd.deltaPosMag );
                outDiff.bodyDiffs.push_back( bd );
                break;
            }
        }
    }

    return true;
}

void
CPhysicsVisualDebuggerSession::ComputeStats( SDebuggerTimelineStats& outStats ) const
{
    outStats = SDebuggerTimelineStats();
    outStats.frameCount = static_cast< UInt32 >( m_frames.size() );

    if ( m_frames.empty() )
    {
        return;
    }

    outStats.totalDurationSec = LodMaxF64( 0.0, m_frames[ m_frames.size() - 1U ].m_simTime - m_frames[ 0 ].m_simTime );

    for ( size_t i = 0; i < m_frames.size(); ++i )
    {
        const SPhysicsTraceFrame& frame = m_frames[ i ];
        const UInt32 bodyCount = static_cast< UInt32 >( frame.m_bodies.size() );
        if ( bodyCount > outStats.maxBodiesInFrame )
        {
            outStats.maxBodiesInFrame = bodyCount;
        }

        outStats.totalContacts += static_cast< UInt32 >( frame.m_contacts.size() );
        outStats.totalSplits += static_cast< UInt32 >( frame.m_splits.size() );
        outStats.totalDebugLines += static_cast< UInt32 >( frame.m_debugLines.size() );

        for ( size_t c = 0; c < frame.m_contacts.size(); ++c )
        {
            outStats.peakNormalImpulse = LodMaxF32( outStats.peakNormalImpulse, frame.m_contacts[ c ].m_normalImpulse );
        }
        for ( size_t c = 0; c < frame.m_forceReports.size(); ++c )
        {
            outStats.peakNormalImpulse = LodMaxF32( outStats.peakNormalImpulse, frame.m_forceReports[ c ].m_normalImpulse );
        }
    }
}

UInt32
CPhysicsVisualDebuggerSession::FindFrameIndexForTime( Float64 simTime ) const
{
    UInt32 bestIdx = 0U;
    for ( size_t i = 0; i < m_frames.size(); ++i )
    {
        if ( m_frames[ i ].m_simTime <= simTime )
        {
            bestIdx = static_cast< UInt32 >( i );
        }
        else
        {
            break;
        }
    }
    return bestIdx;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace PHYSICS */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
