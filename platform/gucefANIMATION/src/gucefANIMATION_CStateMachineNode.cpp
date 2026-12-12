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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_EASINGFUNCTIONS_H
#include "gucefMATH_EasingFunctions.h"
#define GUCEF_MATH_EASINGFUNCTIONS_H
#endif /* GUCEF_MATH_EASINGFUNCTIONS_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#include "gucefANIMATION_CAnimationGraphDefinition.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEFINITION_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#include "gucefANIMATION_CAnimationGraphInstance.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHINSTANCE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H
#include "gucefANIMATION_CAnimationGraphDebugState.h"
#define GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H
#endif /* GUCEF_ANIMATION_CANIMATIONGRAPHDEBUGSTATE_H ? */

#ifndef GUCEF_ANIMATION_CPOSEBLENDER_H
#include "gucefANIMATION_CPoseBlender.h"
#define GUCEF_ANIMATION_CPOSEBLENDER_H
#endif /* GUCEF_ANIMATION_CPOSEBLENDER_H ? */

#ifndef GUCEF_ANIMATION_CPOSESTACK_H
#include "gucefANIMATION_CPoseStack.h"
#define GUCEF_ANIMATION_CPOSESTACK_H
#endif /* GUCEF_ANIMATION_CPOSESTACK_H ? */

#include "gucefANIMATION_CStateMachineNode.h"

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

const char* const CStateMachineNode::KindName = "stateMachine";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CStateMachineNode::ValidateDefinition( const CAnimationGraphNodeDefinition& definition ,
                                       const CAnimationParameterBlock& parameters      ,
                                       CORE::CString::StringVector& inputs             ,
                                       CORE::CString& problem                          )
{GUCEF_TRACE;

    CAnimationStateMachineDefinition stateMachine;
    if ( !stateMachine.Read( definition, parameters, problem ) )
        return false;
    for ( UInt32 s=0; s<stateMachine.GetStateCount(); ++s )
        inputs.push_back( stateMachine.GetState( s ).node );
    return true;
}

/*-------------------------------------------------------------------------*/

CStateMachineNode::CStateMachineNode( void )
    : CIAnimationGraphNode()
    , m_definition()
    , m_states()
    , m_entries()
    , m_entryCount( 0 )
    , m_hasFrozen( false )
    , m_frozenPose()
    , m_frozenWeight( 0.0f )
    , m_stateWeights()
    , m_previousTimes()
    , m_loops()
    , m_nodeIndex( 0 )
    , m_enterPending( false )
    , m_transitionsStarted( 0 )
    , m_freezes( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CStateMachineNode::~CStateMachineNode()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::ValidateSettings( const CAnimationGraphNodeDefinition& definition ,
                                     const CAnimationParameterBlock& parameters      ,
                                     CORE::CString::StringVector& inputs             ,
                                     CORE::CString& problem                          ) const
{GUCEF_TRACE;

    return ValidateDefinition( definition, parameters, inputs, problem );
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::Instantiate( const CAnimationGraphNodeDefinition& definition, UInt32 nodeIndex, SInstantiateContext& context )
{GUCEF_TRACE;

    if ( !m_definition.Read( definition, context.graph->GetParameters(), context.problem ) )
        return false;
    const UInt32 stateCount = m_definition.GetStateCount();
    if ( definition.inputs.size() != stateCount )
    {
        context.problem = "states: the nodes of the states are not resolved";
        return false;
    }
    m_states.assign( stateCount, GUCEF_NULL );
    for ( UInt32 s=0; s<stateCount; ++s )
    {
        m_states[ s ] = context.instance->GetNode( definition.inputs[ s ] );
        if ( GUCEF_NULL == m_states[ s ] )
        {
            context.problem = "states[" + CORE::ToString( s ) + "]: the node \"" + m_definition.GetState( s ).node + "\" is not instantiated";
            return false;
        }
        if ( !m_definition.IsReachable( s ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "StateMachineNode: '" << definition.id << "': the entry state does not reach the state \"" <<
                               m_definition.GetState( s ).id << "\"" );
    }
    m_nodeIndex = nodeIndex;
    SEntry empty;
    empty.state = 0;
    empty.transition = -1;
    empty.from = 0;
    empty.elapsed = 0.0f;
    empty.duration = 0.0f;
    empty.alpha = 1.0f;
    empty.weight = 0.0f;
    empty.ended = false;
    m_entries.assign( m_definition.GetStackCapacity() + 1, empty );
    m_frozenPose.Reserve( context.skeleton->GetBoneCount() );
    m_stateWeights.assign( stateCount, 0.0f );
    m_previousTimes.assign( stateCount, 0.0f );
    m_loops.assign( stateCount, 0 );
    m_transitionsStarted = 0;
    m_freezes = 0;
    StartAtEntry();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::StartAtEntry( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    SEntry& base = m_entries[ 0 ];
    base.state = m_definition.GetEntryState();
    base.transition = -1;
    base.from = base.state;
    base.elapsed = 0.0f;
    base.alpha = 1.0f;
    base.weight = 1.0f;
    base.ended = true;
    m_entryCount = 1;
    m_hasFrozen = false;
    m_frozenWeight = 0.0f;
    m_enterPending = true;
    ComputeWeights();
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::Reset( void )
{GUCEF_TRACE;

    for ( size_t s=0; s<m_states.size(); ++s )
    {
        m_states[ s ]->Reset();
        m_loops[ s ] = 0;
    }
    if ( !m_entries.empty() )
        StartAtEntry();
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::Update( SUpdateContext& context, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( m_enterPending )
    {
        m_enterPending = false;
        context.instance->AddStateEntered( m_nodeIndex, m_entries[ 0 ].state );
    }
    const Float32 dt = context.dt > 0.0f ? context.dt : 0.0f;
    AdvanceTransitions( context, dt );
    ComputeWeights();

    // the states that blend play with their share of the weight; every state is in the stack once
    for ( UInt32 e=0; e<m_entryCount; ++e )
    {
        const UInt32 state = m_entries[ e ].state;
        m_previousTimes[ state ] = m_states[ state ]->GetNormalizedTime();
    }
    for ( UInt32 e=0; e<m_entryCount; ++e )
    {
        const SEntry& entry = m_entries[ e ];
        if ( entry.weight > 0.0f )
        {
            m_states[ entry.state ]->UpdateNode( context, weight * entry.weight );
            if ( m_states[ entry.state ]->GetNormalizedTime() < m_previousTimes[ entry.state ] )
                ++m_loops[ entry.state ];
        }
    }

    // the candidates: those of the current state, or while a transition runs those its interruption mode allows
    const SEntry& top = m_entries[ m_entryCount - 1 ];
    bool fired = false;
    if ( top.transition < 0 )
        fired = TryTransitions( context, top.state, -1 );
    else
    {
        switch ( m_definition.GetTransition( static_cast< UInt32 >( top.transition ) ).interruption )
        {
            case ANIMATIONTRANSITIONINTERRUPTION_SOURCE:
            {
                fired = TryTransitions( context, top.from, top.transition );
                break;
            }
            case ANIMATIONTRANSITIONINTERRUPTION_DESTINATION:
            {
                fired = TryTransitions( context, top.state, top.transition );
                break;
            }
            case ANIMATIONTRANSITIONINTERRUPTION_BOTH:
            {
                fired = TryTransitions( context, top.from, top.transition ) || TryTransitions( context, top.state, top.transition );
                break;
            }
            default:
                break;
        }
    }
    if ( fired )
        ComputeWeights();
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::AdvanceTransitions( SUpdateContext& context, Float32 dt ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    Int32 completed = -1;
    for ( UInt32 e=m_hasFrozen ? 0 : 1; e<m_entryCount; ++e )
    {
        SEntry& entry = m_entries[ e ];
        const CAnimationStateMachineDefinition::STransition& transition = m_definition.GetTransition( static_cast< UInt32 >( entry.transition ) );
        entry.elapsed += dt;
        if ( !( entry.duration > 0.0f ) || entry.elapsed >= entry.duration )
        {
            entry.alpha = 1.0f;
            completed = static_cast< Int32 >( e );
        }
        else
            entry.alpha = MATH::Ease( transition.curve, entry.elapsed / entry.duration );
    }
    if ( completed < 0 )
        return;
    SEntry& done = m_entries[ completed ];
    if ( !done.ended )
    {
        done.ended = true;
        context.instance->AddTransitionEnded( m_nodeIndex, done.from, done.state, false );
    }
    // what is below the completed transition has no share any more
    RemoveOldest( context, static_cast< UInt32 >( completed ) );
    m_hasFrozen = false;
    m_entries[ 0 ].transition = -1;
    m_entries[ 0 ].alpha = 1.0f;
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::ComputeWeights( void ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const size_t states = m_stateWeights.size();
    for ( size_t s=0; s<states; ++s )
        m_stateWeights[ s ] = 0.0f;
    Float32 remaining = 1.0f;
    const UInt32 lowest = m_hasFrozen ? 0 : 1;
    for ( UInt32 e=m_entryCount; e>lowest; --e )
    {
        SEntry& entry = m_entries[ e - 1 ];
        entry.weight = remaining * entry.alpha;
        remaining *= 1.0f - entry.alpha;
        m_stateWeights[ entry.state ] = entry.weight;
    }
    if ( m_hasFrozen )
        m_frozenWeight = remaining;
    else
    {
        m_frozenWeight = 0.0f;
        m_entries[ 0 ].weight = remaining;
        m_stateWeights[ m_entries[ 0 ].state ] = remaining;
    }
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::IsExitTimeReached( UInt32 state, Float32 exitTime ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CIAnimationGraphNode* node = m_states[ state ];
    if ( node->HasEnded() )
        return true;
    const Float32 now = node->GetNormalizedTime();
    const Float32 before = m_previousTimes[ state ];
    const bool wrapped = now < before;
    if ( exitTime < 1.0f )
        return now >= exitTime || ( wrapped && exitTime > before );
    if ( exitTime > 1.0f )
    {
        // once, at that share of the time counted over the loops since the state started
        return static_cast< Float32 >( m_loops[ state ] ) + now >= exitTime;
    }
    // the end of a loop
    return wrapped;
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::IsExitRemainingReached( UInt32 state, Float32 seconds ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CIAnimationGraphNode* node = m_states[ state ];
    if ( node->HasEnded() )
        return true;

    // the same crossing rule as an exit time, at the share of the length that leaves 'seconds' to the end
    const Float32 length = node->GetDuration();
    if ( !( length > 0.0f ) )
        return false;
    const Float32 share = 1.0f - seconds / length;
    if ( !( share > 0.0f ) )
        return true;
    return IsExitTimeReached( state, share );
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::RestartState( UInt32 state, Float32 offset ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    m_states[ state ]->Reset();
    if ( offset > 0.0f )
        m_states[ state ]->SetNormalizedTime( offset );
    m_previousTimes[ state ] = offset;
    m_loops[ state ] = 0;
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::TryTransitions( SUpdateContext& context, UInt32 source, Int32 running ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 current = m_entries[ m_entryCount - 1 ].state;
    const UInt32* candidates = GUCEF_NULL;
    UInt32 count = 0;
    m_definition.GetCandidates( source, candidates, count );
    for ( UInt32 c=0; c<count; ++c )
    {
        const UInt32 index = candidates[ c ];
        if ( static_cast< Int32 >( index ) == running )
            continue;
        const CAnimationStateMachineDefinition::STransition& transition = m_definition.GetTransition( index );
        if ( CAnimationStateMachineDefinition::AnyState == transition.from && transition.to == current && !transition.canTransitionToSelf )
            continue;
        if ( transition.hasExitTime && !IsExitTimeReached( source, transition.exitTime ) )
            continue;
        if ( transition.hasExitRemaining && !IsExitRemainingReached( source, transition.exitRemaining ) )
            continue;
        Int32 group = -1;
        if ( !transition.conditions.IsEmpty() )
        {
            group = transition.conditions.Evaluate( *context.parameters );
            if ( group < 0 )
                continue;
        }
        transition.conditions.ConsumeTriggers( *context.parameters, group );
        StartTransition( context, index, source );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::IsInStack( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    for ( UInt32 e=0; e<m_entryCount; ++e )
    {
        if ( m_entries[ e ].state == state )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::StartTransition( SUpdateContext& context, UInt32 transitionIndex, UInt32 source ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CAnimationStateMachineDefinition::STransition& transition = m_definition.GetTransition( transitionIndex );
    const UInt32 to = transition.to;
    const bool running = m_hasFrozen || m_entryCount > 1;
    SEntry& top = m_entries[ m_entryCount - 1 ];
    if ( running && !top.ended )
    {
        top.ended = true;
        context.instance->AddTransitionEnded( m_nodeIndex, top.from, top.state, true );
    }
    context.instance->AddTransitionStarted( m_nodeIndex, source, to, running );
    ++m_transitionsStarted;

    // the blend lasts its duration, or its share of the length of the source at this moment
    Float32 duration = transition.duration;
    if ( transition.hasDurationFraction )
        duration = transition.durationFraction * m_states[ source ]->GetDuration();

    if ( !( duration > 0.0f ) )
    {
        // a cut: every state leaves, the destination starts alone
        RemoveOldest( context, m_entryCount );
        m_hasFrozen = false;
        RestartState( to, transition.offset );
        SEntry& base = m_entries[ 0 ];
        base.state = to;
        base.transition = -1;
        base.from = source;
        base.elapsed = 0.0f;
        base.duration = 0.0f;
        base.alpha = 1.0f;
        base.weight = 1.0f;
        base.ended = true;
        m_entryCount = 1;
        context.instance->AddStateEntered( m_nodeIndex, to );
        context.instance->AddTransitionEnded( m_nodeIndex, source, to, false );
        return;
    }

    if ( IsInStack( to ) )
    {
        // the destination restarts while it still blends: the whole stack becomes the frozen pose
        Freeze( context, m_entryCount );
    }
    else
    {
        const UInt32 runningCount = m_hasFrozen ? m_entryCount : m_entryCount - 1;
        if ( runningCount + 1 > m_definition.GetStackCapacity() )
            Freeze( context, m_hasFrozen ? 1 : 2 );
    }
    RestartState( to, transition.offset );
    SEntry& entry = m_entries[ m_entryCount++ ];
    entry.state = to;
    entry.transition = static_cast< Int32 >( transitionIndex );
    entry.from = source;
    entry.elapsed = 0.0f;
    entry.duration = duration;
    entry.alpha = MATH::Ease( transition.curve, 0.0f );
    entry.weight = 0.0f;
    entry.ended = false;
    context.instance->AddStateEntered( m_nodeIndex, to );
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::Freeze( SUpdateContext& context, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( count > m_entryCount )
        count = m_entryCount;
    SEvaluateContext evaluation;
    evaluation.poses = context.poses;
    evaluation.rotationMode = context.rotationMode;
    UInt32 e = 0;
    if ( !m_hasFrozen && count > 0 )
    {
        if ( GUCEF_NULL == context.poses || !m_states[ m_entries[ 0 ].state ]->Evaluate( evaluation, m_frozenPose ) )
            m_frozenPose.SetIdentity();
        e = 1;
    }
    for ( ; e<count && GUCEF_NULL != context.poses; ++e )
    {
        const SEntry& entry = m_entries[ e ];
        CPose* scratch = context.poses->Push();
        if ( GUCEF_NULL == scratch )
            break;
        if ( m_states[ entry.state ]->Evaluate( evaluation, *scratch ) )
            CPoseBlender::Blend( m_frozenPose, *scratch, entry.alpha, m_frozenPose, context.rotationMode );
        context.poses->Pop();
    }
    RemoveOldest( context, count );
    m_hasFrozen = true;
    ++m_freezes;
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::RemoveOldest( SUpdateContext& context, UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( count > m_entryCount )
        count = m_entryCount;
    for ( UInt32 e=0; e<count; ++e )
        context.instance->AddStateExited( m_nodeIndex, m_entries[ e ].state );
    for ( UInt32 e=count; e<m_entryCount; ++e )
        m_entries[ e - count ] = m_entries[ e ];
    m_entryCount -= count;
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::Evaluate( SEvaluateContext& context, CPose& out ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    UInt32 e = 0;
    if ( m_hasFrozen )
    {
        if ( !out.CopyFrom( m_frozenPose ) )
            return false;
    }
    else
    {
        if ( !m_states[ m_entries[ 0 ].state ]->Evaluate( context, out ) )
            return false;
        e = 1;
    }
    for ( ; e<m_entryCount; ++e )
    {
        const SEntry& entry = m_entries[ e ];
        if ( !( entry.alpha > 0.0f ) )
            continue;
        CPose* scratch = context.poses->Push();
        if ( GUCEF_NULL == scratch )
            return false;
        const bool ok = m_states[ entry.state ]->Evaluate( context, *scratch ) &&
                        CPoseBlender::Blend( out, *scratch, entry.alpha, out, context.rotationMode );
        context.poses->Pop();
        if ( !ok )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CStateMachineNode::GetPoseStackDepth( void ) const
{GUCEF_TRACE;

    UInt32 depth = 0;
    for ( size_t s=0; s<m_states.size(); ++s )
    {
        const UInt32 state = m_states[ s ]->GetPoseStackDepth() + 1;
        depth = state > depth ? state : depth;
    }
    return depth;
}

/*-------------------------------------------------------------------------*/

Float32
CStateMachineNode::GetNormalizedTime( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0 == m_entryCount ? 0.0f : m_states[ m_entries[ m_entryCount - 1 ].state ]->GetNormalizedTime();
}

/*-------------------------------------------------------------------------*/

Float32
CStateMachineNode::GetDuration( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0 == m_entryCount ? 0.0f : m_states[ m_entries[ m_entryCount - 1 ].state ]->GetDuration();
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::HasEnded( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0 != m_entryCount && m_states[ m_entries[ m_entryCount - 1 ].state ]->HasEnded();
}

/*-------------------------------------------------------------------------*/

UInt32
CStateMachineNode::GetPendingEventCapacity( void ) const
{GUCEF_TRACE;

    // per update: the entry state, a completion with the states that leave, and a start with the states that leave
    return 2 * ( m_definition.GetStackCapacity() + 1 ) + 8;
}

/*-------------------------------------------------------------------------*/

const CORE::CString*
CStateMachineNode::GetStateName( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return state < m_definition.GetStateCount() ? &m_definition.GetState( state ).id : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CStateMachineNode::FillDebugState( UInt32 nodeIndex, UInt32 /*updateSerial*/, CAnimationGraphDebugState& state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0 == m_entryCount )
        return;
    CAnimationGraphDebugState::SStateMachineRecord machine;
    machine.node = nodeIndex;
    machine.currentState = m_entries[ m_entryCount - 1 ].state;
    machine.currentStateId = &m_definition.GetState( machine.currentState ).id;
    machine.firstState = state.GetStateCount();
    machine.stateCount = m_entryCount;
    machine.runningTransitions = GetRunningTransitionCount();
    machine.frozenWeight = m_frozenWeight;
    state.AddStateMachine( machine );
    for ( UInt32 e=0; e<m_entryCount; ++e )
    {
        const SEntry& entry = m_entries[ e ];
        CAnimationGraphDebugState::SStateRecord record;
        record.stateMachineNode = nodeIndex;
        record.state = entry.state;
        record.stateId = &m_definition.GetState( entry.state ).id;
        record.weight = entry.weight;
        record.normalizedTime = m_states[ entry.state ]->GetNormalizedTime();
        if ( entry.transition >= 0 )
        {
            record.transitionFrom = static_cast< Int32 >( entry.from );
            record.transitionProgress = entry.alpha;
            record.transitionElapsed = entry.elapsed;
            record.transitionDuration = entry.duration;
            record.interrupted = entry.ended;
        }
        state.AddState( record );
    }
}

/*-------------------------------------------------------------------------*/

const CAnimationStateMachineDefinition&
CStateMachineNode::GetDefinition( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_definition;
}

/*-------------------------------------------------------------------------*/

UInt32
CStateMachineNode::GetCurrentState( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return 0 == m_entryCount ? 0 : m_entries[ m_entryCount - 1 ].state;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CStateMachineNode::GetCurrentStateName( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const CORE::CString* name = GetStateName( GetCurrentState() );
    return GUCEF_NULL != name ? *name : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

UInt32
CStateMachineNode::GetRunningTransitionCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    if ( 0 == m_entryCount )
        return 0;
    return m_hasFrozen ? m_entryCount : m_entryCount - 1;
}

/*-------------------------------------------------------------------------*/

Float32
CStateMachineNode::GetStateWeight( UInt32 state ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return state < m_stateWeights.size() ? m_stateWeights[ state ] : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CStateMachineNode::GetFrozenWeight( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_frozenWeight;
}

/*-------------------------------------------------------------------------*/

UInt32
CStateMachineNode::GetTransitionsStarted( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_transitionsStarted;
}

/*-------------------------------------------------------------------------*/

UInt32
CStateMachineNode::GetFreezeCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_freezes;
}

/*-------------------------------------------------------------------------*/

bool
CStateMachineNode::IsHistoryDependent( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
