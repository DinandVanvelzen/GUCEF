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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#include "gucefANIMATION_CAnimationGlobal.h"
#define GUCEF_ANIMATION_CANIMATIONGLOBAL_H
#endif /* GUCEF_ANIMATION_CANIMATIONGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#include "gucefANIMATION_CAnimationNameTable.h"
#define GUCEF_ANIMATION_CANIMATIONNAMETABLE_H
#endif /* GUCEF_ANIMATION_CANIMATIONNAMETABLE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#include "gucefANIMATION_CAnimationBindingCache.h"
#define GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H
#endif /* GUCEF_ANIMATION_CANIMATIONBINDINGCACHE_H ? */

#ifndef GUCEF_ANIMATION_CPOSE_H
#include "gucefANIMATION_CPose.h"
#define GUCEF_ANIMATION_CPOSE_H
#endif /* GUCEF_ANIMATION_CPOSE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H
#include "gucefANIMATION_CAnimationGraphDebugState.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H ? */

#include "gucefANIMATION_CAnimationGraphInstance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CAnimationGraphInstance::AnimationNotifyEvent = "GUCEF::ANIMATION::CAnimationGraphInstance::AnimationNotifyEvent";
const CORE::CEvent CAnimationGraphInstance::StateEnteredEvent = "GUCEF::ANIMATION::CAnimationGraphInstance::StateEnteredEvent";
const CORE::CEvent CAnimationGraphInstance::StateExitedEvent = "GUCEF::ANIMATION::CAnimationGraphInstance::StateExitedEvent";
const CORE::CEvent CAnimationGraphInstance::TransitionStartedEvent = "GUCEF::ANIMATION::CAnimationGraphInstance::TransitionStartedEvent";
const CORE::CEvent CAnimationGraphInstance::TransitionEndedEvent = "GUCEF::ANIMATION::CAnimationGraphInstance::TransitionEndedEvent";
const CORE::CEvent CAnimationGraphInstance::ClipEndedEvent = "GUCEF::ANIMATION::CAnimationGraphInstance::ClipEndedEvent";

const Float32 CAnimationGraphInstance::DefaultCaptureStep = 1.0f / 120.0f;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::RegisterEvents( void )
{GUCEF_TRACE;

    AnimationNotifyEvent.Initialize();
    StateEnteredEvent.Initialize();
    StateExitedEvent.Initialize();
    TransitionStartedEvent.Initialize();
    TransitionEndedEvent.Initialize();
    ClipEndedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CAnimationGraphInstance::CAnimationGraphInstance( void )
    : CORE::CNotifier()
    , m_definition()
    , m_skeleton()
    , m_parameters()
    , m_nodeObjects()
    , m_nodes()
    , m_root( GUCEF_NULL )
    , m_syncGroups()
    , m_syncCapacities()
    , m_poses()
    , m_events()
    , m_rootMotion()
    , m_pending()
    , m_pendingCount( 0 )
    , m_pendingOverflow( 0 )
    , m_eventsPending( false )
    , m_notifyData()
    , m_clipEndedData()
    , m_stateData()
    , m_transitionData()
    , m_updateSerial( 0 )
    , m_keepUnusedTriggers( false )
    , m_rootMotionMode( ROOTMOTIONMODE_EXTRACT )
    , m_rotationMode( ROTATIONBLENDMODE_NLERP )
    , m_eventCapacity( CAnimationEventBuffer::DefaultCapacity )
    , m_eventTriggerWeight( CAnimationPlayer::DefaultEventTriggerWeight )
    , m_groundProbe( GUCEF_NULL )
    , m_historyDependent( false )
    , m_owner( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CAnimationGraphInstance::~CAnimationGraphInstance()
{GUCEF_TRACE;

    Release();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAnimationGraphInstance::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CAnimationGraphInstance";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::CheckOwner( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    #ifdef GUCEF_ANIMATION_DEBUG_MODE
    const GUCEF::TThreadId current = MT::GetCurrentThreadID();
    if ( 0 == m_owner )
        m_owner = current;
    GUCEF_ANIMATION_ASSERT( m_owner == current );
    #endif
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::ReleaseOwnerThread( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_owner = 0;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( GUCEF_NULL != m_nodes[ n ] )
            m_nodes[ n ]->ReleaseOwnerThread();
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::Release( void )
{GUCEF_TRACE;

    // parents first: a node may refer to its inputs while it is destroyed
    for ( size_t n=m_nodeObjects.size(); n>0; --n )
        m_nodeObjects[ n - 1 ] = TNodePtr();
    m_nodeObjects.clear();
    m_nodes.clear();
    m_root = GUCEF_NULL;
    m_syncGroups.clear();
    m_syncCapacities.clear();
    m_pendingCount = 0;
    m_eventsPending = false;
    m_events.Clear();
    m_definition = TAnimationGraphDefinitionPtr();
    m_skeleton = TSkeletonDefinitionPtr();
    m_parameters.Clear();
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::Instantiate( const TAnimationGraphDefinitionPtr& definition    ,
                                      const TSkeletonDefinitionPtr& skeleton            ,
                                      const TRigMappingPtr& mapping                     ,
                                      CAnimationBindingCache* bindings                  ,
                                      CORE::CString* problem                            )
{GUCEF_TRACE;

    Release();
    CORE::CString reason;
    if ( definition.IsNULL() || !definition->IsFinalized() )
        reason = "the graph definition is missing or not finalised";
    else
    if ( skeleton.IsNULL() || 0 == skeleton->GetBoneCount() )
        reason = "the skeleton is missing or has no bones";
    if ( reason.IsNULLOrEmpty() )
    {
        CORE::CString::StringSet missing;
        if ( !definition->HasAllClips( &missing ) )
            reason = "the clip \"" + *missing.begin() + "\" is not loaded";
    }
    if ( !reason.IsNULLOrEmpty() )
    {
        if ( GUCEF_NULL != problem )
            *problem = reason;
        return false;
    }

    m_definition = definition;
    m_skeleton = skeleton;
    m_parameters = definition->GetParameters();
    m_parameters.ResetToDefaults();
    m_syncGroups.resize( definition->GetSyncGroupCount() );
    m_syncCapacities.assign( definition->GetSyncGroupCount(), 0 );

    CAnimationBindingCache localBindings( CAnimationGlobal::Instance()->GetRigProfileRegistry() );
    CIAnimationGraphNode::SInstantiateContext context;
    context.instance = this;
    context.graph = definition.GetPointerAlways();
    context.skeleton = skeleton;
    context.mapping = mapping;
    context.bindings = GUCEF_NULL != bindings ? bindings : &localBindings;
    context.rootMotionMode = m_rootMotionMode;
    context.eventTriggerWeight = m_eventTriggerWeight;

    m_nodes.assign( definition->GetNodeCount(), GUCEF_NULL );
    m_nodeObjects.assign( definition->GetNodeCount(), TNodePtr() );
    const CAnimationGraphNodeRegistry& registry = CAnimationGlobal::Instance()->GetGraphNodeRegistry();
    const CAnimationGraphDefinition::TUInt32Vector& order = definition->GetEvaluationOrder();
    for ( size_t e=0; e<order.size(); ++e )
    {
        const UInt32 index = order[ e ];
        const CAnimationGraphNodeDefinition& node = definition->GetNode( index );
        m_nodeObjects[ index ] = registry.CreateNode( node.kind );
        m_nodes[ index ] = m_nodeObjects[ index ].GetPointerAlways();
        if ( GUCEF_NULL == m_nodes[ index ] )
            reason = "nodes[" + CORE::ToString( index ) + "] '" + node.id + "': unknown node kind \"" + node.kind + "\"";
        else
        if ( !m_nodes[ index ]->Instantiate( node, index, context ) )
            reason = "nodes[" + CORE::ToString( index ) + "] '" + node.id + "': " + context.problem;
        if ( !reason.IsNULLOrEmpty() )
        {
            Release();
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AnimationGraphInstance: Cannot instantiate the graph: " << reason );
            if ( GUCEF_NULL != problem )
                *problem = reason;
            return false;
        }
    }
    m_root = m_nodes[ definition->GetRootIndex() ];
    m_historyDependent = false;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( GUCEF_NULL != m_nodes[ n ] && m_nodes[ n ]->IsHistoryDependent() )
            m_historyDependent = true;
    }

    for ( size_t g=0; g<m_syncGroups.size(); ++g )
        m_syncGroups[ g ].Reserve( m_syncCapacities[ g ] );
    const UInt32 depth = m_root->GetPoseStackDepth();
    m_poses.Reset( skeleton->GetBoneCount(), depth > 0 ? depth : 1 );
    m_events.SetCapacity( m_eventCapacity );
    SPending empty;
    empty.kind = PENDING_CLIP_ENDED;
    empty.node = 0;
    empty.from = 0;
    empty.to = 0;
    empty.flag = false;
    empty.clipEventsBefore = 0;
    UInt32 pendingCapacity = 2 * definition->GetNodeCount() + 4;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( GUCEF_NULL != m_nodes[ n ] )
            pendingCapacity += m_nodes[ n ]->GetPendingEventCapacity();
    }
    m_pending.assign( pendingCapacity, empty );
    m_updateSerial = 0;
    m_pendingCount = 0;
    m_pendingOverflow = 0;
    m_eventsPending = false;
    m_rootMotion.Begin();
    m_rootMotion.ResetTotal();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::IsInstantiated( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return GUCEF_NULL != m_root;
}

/*-------------------------------------------------------------------------*/

const TAnimationGraphDefinitionPtr&
CAnimationGraphInstance::GetDefinition( void ) const
{GUCEF_TRACE;

    return m_definition;
}

/*-------------------------------------------------------------------------*/

const TSkeletonDefinitionPtr&
CAnimationGraphInstance::GetSkeleton( void ) const
{GUCEF_TRACE;

    return m_skeleton;
}

/*-------------------------------------------------------------------------*/

CAnimationParameterBlock&
CAnimationGraphInstance::GetParameters( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_parameters;
}

/*-------------------------------------------------------------------------*/

const CAnimationParameterBlock&
CAnimationGraphInstance::GetParameters( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_parameters;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::SetRootMotionMode( TRootMotionMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    m_rootMotionMode = mode;
    for ( size_t n=0; n<m_nodes.size(); ++n )
    {
        if ( GUCEF_NULL != m_nodes[ n ] )
            m_nodes[ n ]->SetRootMotionMode( mode );
    }
}

/*-------------------------------------------------------------------------*/

TRootMotionMode
CAnimationGraphInstance::GetRootMotionMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootMotionMode;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::SetRotationBlendMode( TRotationBlendMode mode ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_rotationMode = mode;
}

/*-------------------------------------------------------------------------*/

TRotationBlendMode
CAnimationGraphInstance::GetRotationBlendMode( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rotationMode;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::SetEventBufferCapacity( UInt32 capacity )
{GUCEF_TRACE;

    m_eventCapacity = capacity;
    m_events.SetCapacity( capacity );
    m_pendingCount = 0;
    m_eventsPending = false;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::SetEventTriggerWeight( Float32 weight )
{GUCEF_TRACE;

    m_eventTriggerWeight = weight;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::Reset( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( GUCEF_NULL != m_root )
        m_root->Reset();
    m_parameters.ResetToDefaults();
    m_events.Clear();
    m_pendingCount = 0;
    m_eventsPending = false;
    m_rootMotion.Begin();
    m_rootMotion.ResetTotal();
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::Update( Float32 dt ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( GUCEF_NULL == m_root )
        return;
    m_events.Clear();
    m_pendingCount = 0;
    m_rootMotion.Begin();
    ++m_updateSerial;
    const size_t groups = m_syncGroups.size();
    for ( size_t g=0; g<groups; ++g )
        m_syncGroups[ g ].Clear();

    CIAnimationGraphNode::SUpdateContext context;
    context.dt = dt;
    context.parameters = &m_parameters;
    context.events = &m_events;
    context.rootMotion = &m_rootMotion;
    context.instance = this;
    context.poses = &m_poses;
    context.rotationMode = m_rotationMode;
    context.updateSerial = m_updateSerial;
    m_root->UpdateNode( context, 1.0f );

    // the sync groups shared between nodes play after every node registered its members
    for ( size_t g=0; g<groups; ++g )
        m_syncGroups[ g ].Advance( dt, &m_events, &m_rootMotion );

    m_rootMotion.End();
    if ( m_keepUnusedTriggers )
        m_parameters.AgeTriggers();
    else
        m_parameters.ClearTriggers();
    m_eventsPending = m_events.GetCount() > 0 || m_pendingCount > 0;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::Evaluate( CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( GUCEF_NULL == m_root || out.GetBoneCount() != m_poses.GetBoneCount() )
        return false;
    CIAnimationGraphNode::SEvaluateContext context;
    context.poses = &m_poses;
    context.rotationMode = m_rotationMode;
    out.ClearFlags();
    const bool ok = m_root->Evaluate( context, out );
    GUCEF_ANIMATION_ASSERT( 0 == m_poses.GetDepth() );
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::EvaluateAt( Float64 t, const CAnimationParameterBlock& parameters, CPose& out, Float32 step ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    CheckOwner();
    if ( GUCEF_NULL == m_root || !( step > 0.0f ) || !( t >= 0.0 ) || &parameters == &m_parameters )
        return false;
    Reset();
    if ( !m_parameters.CopyValuesFrom( parameters ) )
        return false;
    if ( !m_historyDependent )
    {
        Update( static_cast< Float32 >( t ) );
    }
    else
    {
        // whole steps, then the rest; the triggers given count for the first step only. A rest below a thousandth of a
        // step is rounding of the step and counts as a whole one, so 2 s in steps of 1/120 are 240 steps
        const Float64 fixed = static_cast< Float64 >( step );
        const UInt64 steps = static_cast< UInt64 >( t / fixed + 0.001 );
        for ( UInt64 s=0; s<steps; ++s )
            Update( step );
        const Float64 rest = t - static_cast< Float64 >( steps ) * fixed;
        if ( rest > 0.001 * fixed || 0 == steps )
            Update( static_cast< Float32 >( rest > 0.0 ? rest : 0.0 ) );
    }
    m_events.Clear();
    m_pendingCount = 0;
    m_eventsPending = false;
    return Evaluate( out );
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::IsHistoryDependent( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_historyDependent;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::SetGroundProbe( const CIAnimationGroundProbe* probe ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_groundProbe = probe;
}

/*-------------------------------------------------------------------------*/

const CIAnimationGroundProbe*
CAnimationGraphInstance::GetGroundProbe( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_groundProbe;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::DispatchEvents( void )
{
    CheckOwner();
    if ( !m_eventsPending || m_definition.IsNULL() )
        return true;
    m_eventsPending = false;

    const CAnimationGraphDefinition& definition = *m_definition;
    const CAnimationNameTable& names = CAnimationGlobal::Instance()->GetNameTable();
    const UInt32 records = m_events.GetCount();
    UInt32 record = 0;
    for ( UInt32 p=0; p<=m_pendingCount; ++p )
    {
        // the clip events before the next other event, then that event
        const UInt32 until = p < m_pendingCount ? m_pending[ p ].clipEventsBefore : records;
        for ( ; record<until && record<records; ++record )
        {
            const CAnimationEventBuffer::SRecord& r = m_events.GetRecord( record );
            const CORE::CString* stringValue = r.stringIndex >= 0 ? &m_events.GetString( r ) : GUCEF_NULL;
            const CORE::CString* nodeId = r.source < definition.GetNodeCount() ? &definition.GetNode( r.source ).id : GUCEF_NULL;
            m_notifyData.SetNotify( r.id, &names.GetName( r.id ), r.intValue, r.floatValue, stringValue, r.source, nodeId, r.weight, r.time );
            if ( !NotifyObservers( AnimationNotifyEvent, &m_notifyData ) )
                return false;
        }
        if ( p < m_pendingCount )
        {
            const SPending& pending = m_pending[ p ];
            const CORE::CString* nodeId = pending.node < definition.GetNodeCount() ? &definition.GetNode( pending.node ).id : GUCEF_NULL;
            const CIAnimationGraphNode* node = pending.node < m_nodes.size() ? m_nodes[ pending.node ] : GUCEF_NULL;
            switch ( pending.kind )
            {
                case PENDING_CLIP_ENDED:
                {
                    m_clipEndedData.SetSource( pending.node, nodeId );
                    if ( !NotifyObservers( ClipEndedEvent, &m_clipEndedData ) )
                        return false;
                    break;
                }
                case PENDING_STATE_ENTERED:
                case PENDING_STATE_EXITED:
                {
                    const CORE::CString* state = GUCEF_NULL != node ? node->GetStateName( pending.from ) : GUCEF_NULL;
                    m_stateData.SetStates( pending.node, nodeId, state, GUCEF_NULL, false );
                    if ( !NotifyObservers( PENDING_STATE_ENTERED == pending.kind ? StateEnteredEvent : StateExitedEvent, &m_stateData ) )
                        return false;
                    break;
                }
                default:
                {
                    const CORE::CString* from = GUCEF_NULL != node ? node->GetStateName( pending.from ) : GUCEF_NULL;
                    const CORE::CString* to = GUCEF_NULL != node ? node->GetStateName( pending.to ) : GUCEF_NULL;
                    m_transitionData.SetStates( pending.node, nodeId, from, to, pending.flag );
                    if ( !NotifyObservers( PENDING_TRANSITION_STARTED == pending.kind ? TransitionStartedEvent : TransitionEndedEvent, &m_transitionData ) )
                        return false;
                    break;
                }
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CAnimationEventBuffer&
CAnimationGraphInstance::GetEventBuffer( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_events;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphInstance::GetPendingEventCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_eventsPending ? m_events.GetCount() + m_pendingCount : 0;
}

/*-------------------------------------------------------------------------*/

const CRootMotionAccumulator&
CAnimationGraphInstance::GetRootMotion( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootMotion;
}

/*-------------------------------------------------------------------------*/

SRootMotionSample
CAnimationGraphInstance::GetRootMotionDelta( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_rootMotion.GetDelta();
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphInstance::GetNodeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_nodes.size() );
}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode*
CAnimationGraphInstance::GetNode( UInt32 index ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return index < m_nodes.size() ? m_nodes[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CIAnimationGraphNode*
CAnimationGraphInstance::FindNode( const CORE::CString& id ) const
{GUCEF_TRACE;

    if ( m_definition.IsNULL() )
        return GUCEF_NULL;
    const Int32 index = m_definition->FindNode( id );
    return index >= 0 ? GetNode( static_cast< UInt32 >( index ) ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CPoseStack&
CAnimationGraphInstance::GetPoseStack( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_poses;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::ReserveSyncMembers( UInt32 group, UInt32 count )
{GUCEF_TRACE;

    if ( group >= m_syncCapacities.size() )
        return false;
    m_syncCapacities[ group ] += count;
    return true;
}

/*-------------------------------------------------------------------------*/

CAnimationSyncGroup*
CAnimationGraphInstance::GetSyncGroup( UInt32 group ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return group < m_syncGroups.size() ? &m_syncGroups[ group ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::AddPending( UInt32 kind, UInt32 nodeIndex, UInt32 from, UInt32 to, bool flag ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_pendingCount >= m_pending.size() )
    {
        ++m_pendingOverflow;
        return;
    }
    SPending& pending = m_pending[ m_pendingCount++ ];
    pending.kind = kind;
    pending.node = nodeIndex;
    pending.from = from;
    pending.to = to;
    pending.flag = flag;
    pending.clipEventsBefore = m_events.GetCount();
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::AddClipEnded( UInt32 nodeIndex ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    AddPending( PENDING_CLIP_ENDED, nodeIndex, 0, 0, false );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::AddStateEntered( UInt32 nodeIndex, UInt32 state ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    AddPending( PENDING_STATE_ENTERED, nodeIndex, state, state, false );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::AddStateExited( UInt32 nodeIndex, UInt32 state ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    AddPending( PENDING_STATE_EXITED, nodeIndex, state, state, false );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::AddTransitionStarted( UInt32 nodeIndex, UInt32 from, UInt32 to, bool interrupting ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    AddPending( PENDING_TRANSITION_STARTED, nodeIndex, from, to, interrupting );
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::AddTransitionEnded( UInt32 nodeIndex, UInt32 from, UInt32 to, bool interrupted ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    AddPending( PENDING_TRANSITION_ENDED, nodeIndex, from, to, interrupted );
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphInstance::GetPendingOverflowCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_pendingOverflow;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::SetKeepUnusedTriggers( bool keep ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_keepUnusedTriggers = keep;
}

/*-------------------------------------------------------------------------*/

bool
CAnimationGraphInstance::GetKeepUnusedTriggers( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_keepUnusedTriggers;
}

/*-------------------------------------------------------------------------*/

UInt32
CAnimationGraphInstance::GetUpdateSerial( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_updateSerial;
}

/*-------------------------------------------------------------------------*/

void
CAnimationGraphInstance::GetDebugState( CAnimationGraphDebugState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    state.Clear();
    state.SetUpdateSerial( m_updateSerial );
    if ( m_definition.IsNULL() )
        return;
    const CAnimationGraphDefinition& definition = *m_definition;
    const size_t count = m_nodes.size();
    for ( size_t n=0; n<count; ++n )
    {
        const CIAnimationGraphNode* node = m_nodes[ n ];
        if ( GUCEF_NULL == node )
            continue;
        CAnimationGraphDebugState::SNodeRecord record;
        record.node = static_cast< UInt32 >( n );
        record.id = &definition.GetNode( record.node ).id;
        record.weight = node->GetUpdateWeight( m_updateSerial );
        record.normalizedTime = node->GetNormalizedTime();
        state.AddNode( record );
        node->FillDebugState( record.node, m_updateSerial, state );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
