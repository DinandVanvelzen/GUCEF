/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */


#include "gucefBEHAVETREE_CBehaviorTreeInstance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CBehaviorTreeInstance::NoIndex = 0xFFFFFFFF;

/*-------------------------------------------------------------------------*/

CBehaviorTreeInstance::CBehaviorTreeInstance( const TBehaviorTreeDefinitionNoLockPtr& definition ,
                                              CBlackboard& blackboard                            ,
                                              CIBehaveAgent& agent                                   ,
                                              CBehaveTaskRegistry& taskRegistry                      ,
                                              const CBehaviorTreeRegistry* treeRegistry          ,
                                              const UInt64 randomSeed                            )
    : m_definition( definition )
    , m_blackboard( &blackboard )
    , m_agent( &agent )
    , m_taskRegistry( &taskRegistry )
    , m_treeRegistry( treeRegistry )
    , m_random( MATH::CPcg32( randomSeed, 54 ) )
    , m_states()
    , m_lastResult( BEHAVENODESTATUS_INACTIVE )
{GUCEF_TRACE;

    if ( !m_definition.IsNULL() && !m_definition->GetRoot().IsNULL() )
        BuildStates( m_definition->GetRoot().GetPointer(), NoIndex );
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeInstance::~CBehaviorTreeInstance()
{GUCEF_TRACE;

    Abort();
    for ( size_t i=0; i<m_states.size(); ++i )
    {
        GUCEF_DELETE m_states[ i ].m_subInstance;
        m_states[ i ].m_subInstance = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeInstance::BuildStates( const CBehaviorTreeNodeDefinition* definition, const UInt32 parentIndex )
{GUCEF_TRACE;

    const UInt32 index = (UInt32) m_states.size();
    m_states.push_back( CBehaviorTreeNodeState() );
    m_states[ index ].m_definition = definition;
    m_states[ index ].m_parentIndex = parentIndex;
    m_states[ index ].m_decoratorResults.resize( definition->GetDecorators().size(), 0 );
    m_states[ index ].m_decoratorCounters.resize( definition->GetDecorators().size(), 0 );
    m_states[ index ].m_serviceRemaining.resize( definition->GetServices().size(), 0.0f );
    m_states[ index ].m_serviceElapsed.resize( definition->GetServices().size(), 0.0f );

    const CBehaviorTreeNodeDefinition::TChildVector& children = definition->GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
    {
        if ( children[ i ].IsNULL() )
            continue;
        const UInt32 childIndex = BuildStates( children[ i ].GetPointer(), index );
        m_states[ index ].m_childIndices.push_back( childIndex );
    }
    return index;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::Update( const Float32 deltaSeconds )
{GUCEF_TRACE;

    if ( m_states.empty() )
    {
        m_lastResult = BEHAVENODESTATUS_FAILED;
        return m_lastResult;
    }

    if ( BEHAVENODESTATUS_RUNNING == m_states[ 0 ].m_status )
    {
        CheckObservers( 0 );
    }
    else
    {
        if ( !EvaluateDecorators( 0, true ) )
        {
            m_lastResult = BEHAVENODESTATUS_FAILED;
            return m_lastResult;
        }
    }

    m_lastResult = TickNode( 0, deltaSeconds );
    return m_lastResult;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::Abort( void )
{GUCEF_TRACE;

    if ( !m_states.empty() && BEHAVENODESTATUS_RUNNING == m_states[ 0 ].m_status )
        AbortSubtree( 0 );
    for ( size_t i=0; i<m_states.size(); ++i )
        m_states[ i ].m_pendingResult = BEHAVENODESTATUS_INACTIVE;
    m_lastResult = BEHAVENODESTATUS_INACTIVE;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::IsRunning( void ) const
{GUCEF_TRACE;

    return !m_states.empty() && BEHAVENODESTATUS_RUNNING == m_states[ 0 ].m_status;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::GetLastResult( void ) const
{GUCEF_TRACE;

    return m_lastResult;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeInstance::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_states.size();
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::IsNodeRunning( const CString& nodeName ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_states.size(); ++i )
        if ( BEHAVENODESTATUS_RUNNING == m_states[ i ].m_status && m_states[ i ].m_definition->GetName() == nodeName )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::GetRunningNodeNames( GUCEF::vector< CString >& names ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_states.size(); ++i )
        if ( BEHAVENODESTATUS_RUNNING == m_states[ i ].m_status )
            names.push_back( m_states[ i ].m_definition->GetName() );
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::ReportMissing( const CString& kind, const CString& className )
{GUCEF_TRACE;

    if ( m_taskRegistry->MarkMissingReported( kind, className ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeInstance: no " << kind << " handler is registered for the class \"" << className << "\", the nodes that need it fail" );
    }
}

/*-------------------------------------------------------------------------*/

Float32
CBehaviorTreeInstance::NextInterval( const Float32 interval, const Float32 deviation )
{GUCEF_TRACE;

    Float32 seconds = interval;
    if ( deviation > 0.0f )
        seconds += m_random.Range( -deviation, deviation );
    return seconds < 0.0f ? 0.0f : seconds;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeInstance::GetObservedCounter( const CBehaviorTreeDecoratorDefinition& decorator ) const
{GUCEF_TRACE;

    UInt32 keyIndex = 0;
    if ( BTDECORATORTYPE_BLACKBOARD == decorator.GetDecoratorType() && m_blackboard->FindKeyIndex( decorator.GetCondition().GetKeyName(), keyIndex ) )
        return m_blackboard->GetChangeCounter( keyIndex );
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::EvaluateDecorator( const UInt32 nodeIndex, const UInt32 decoratorIndex )
{GUCEF_TRACE;

    const CBehaviorTreeDecoratorDefinition& decorator = m_states[ nodeIndex ].m_definition->GetDecorators()[ decoratorIndex ];
    bool result = false;
    if ( BTDECORATORTYPE_BLACKBOARD == decorator.GetDecoratorType() )
    {
        result = decorator.GetCondition().Evaluate( *m_blackboard );
    }
    else
    {
        CIExternalDecoratorHandler* handler = m_taskRegistry->FindDecorator( decorator.GetClassName() );
        if ( GUCEF_NULL == handler )
        {
            ReportMissing( "decorator", decorator.GetClassName() );
            return false;
        }
        result = handler->Evaluate( decorator.GetClassName(), decorator.GetParameters(), *m_blackboard, *m_agent, nodeIndex );
    }
    return decorator.IsConditionInverted() ? !result : result;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::EvaluateDecorators( const UInt32 nodeIndex, const bool isRecorded )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
    CBehaviorTreeNodeDefinition::TResultVector results;
    for ( size_t i=0; i<decorators.size(); ++i )
    {
        const bool result = EvaluateDecorator( nodeIndex, (UInt32) i );
        results.push_back( result ? 1 : 0 );
        if ( isRecorded )
        {
            state.m_decoratorResults[ i ] = result ? 1 : 0;
            state.m_decoratorCounters[ i ] = GetObservedCounter( decorators[ i ] );
        }
    }
    return state.m_definition->CombineDecoratorResults( results );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::HasObserver( const UInt32 nodeIndex, const bool isSelf ) const
{GUCEF_TRACE;

    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = m_states[ nodeIndex ].m_definition->GetDecorators();
    for ( size_t i=0; i<decorators.size(); ++i )
    {
        const TBehaviorTreeFlowAbortMode mode = decorators[ i ].GetFlowAbortMode();
        if ( BTFLOWABORT_BOTH == mode || ( isSelf ? BTFLOWABORT_SELF == mode : BTFLOWABORT_LOWER_PRIORITY == mode ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::PollDecorators( const UInt32 nodeIndex, const bool isSelf )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
    bool isTriggered = false;
    for ( size_t i=0; i<decorators.size(); ++i )
    {
        const TBehaviorTreeFlowAbortMode mode = decorators[ i ].GetFlowAbortMode();
        const bool isObserving = BTFLOWABORT_BOTH == mode || ( isSelf ? BTFLOWABORT_SELF == mode : BTFLOWABORT_LOWER_PRIORITY == mode );

        const bool result = EvaluateDecorator( nodeIndex, (UInt32) i );
        const UInt32 counter = GetObservedCounter( decorators[ i ] );
        const bool isChanged = BTOBSERVERNOTIFY_ON_VALUE_CHANGE == decorators[ i ].GetObserverNotify() ?
                               counter != state.m_decoratorCounters[ i ] : ( result ? 1 : 0 ) != state.m_decoratorResults[ i ];
        if ( isObserving && isChanged )
            isTriggered = true;
        state.m_decoratorResults[ i ] = result ? 1 : 0;
        state.m_decoratorCounters[ i ] = counter;
    }
    return isTriggered;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::CheckObservers( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    if ( BEHAVENODESTATUS_RUNNING != state.m_status )
        return false;

    if ( HasObserver( nodeIndex, true ) && PollDecorators( nodeIndex, true ) && !EvaluateDecorators( nodeIndex, false ) )
    {
        AbortSubtree( nodeIndex );
        state.m_pendingResult = BEHAVENODESTATUS_FAILED;
        return true;
    }

    const TBehaviorTreeNodeType nodeType = state.m_definition->GetNodeType();
    if ( BTNODETYPE_SELECTOR == nodeType || BTNODETYPE_SEQUENCE == nodeType )
    {
        const UInt32 running = state.m_activeChild;
        for ( UInt32 j=0; j<running && j<state.m_childIndices.size(); ++j )
        {
            const UInt32 childIndex = state.m_childIndices[ j ];
            if ( HasObserver( childIndex, false ) && PollDecorators( childIndex, false ) && EvaluateDecorators( childIndex, false ) )
            {
                if ( running < state.m_childIndices.size() )
                    AbortSubtree( state.m_childIndices[ running ] );
                state.m_activeChild = j;
                return true;
            }
        }
        if ( running < state.m_childIndices.size() )
            return CheckObservers( state.m_childIndices[ running ] );
        return false;
    }
    if ( BTNODETYPE_SIMPLE_PARALLEL == nodeType )
    {
        for ( size_t i=0; i<state.m_childIndices.size(); ++i )
            if ( CheckObservers( state.m_childIndices[ i ] ) )
                return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::ActivateServices( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TServiceVector& services = state.m_definition->GetServices();
    for ( size_t i=0; i<services.size(); ++i )
    {
        state.m_serviceRemaining[ i ] = NextInterval( services[ i ].GetInterval(), services[ i ].GetRandomDeviation() );
        state.m_serviceElapsed[ i ] = 0.0f;
        CIExternalServiceHandler* handler = m_taskRegistry->FindService( services[ i ].GetClassName() );
        if ( GUCEF_NULL == handler )
            ReportMissing( "service", services[ i ].GetClassName() );
        else
            handler->Activate( services[ i ].GetClassName(), services[ i ].GetParameters(), *m_blackboard, *m_agent, nodeIndex );
    }
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::DeactivateServices( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TServiceVector& services = state.m_definition->GetServices();
    for ( size_t i=0; i<services.size(); ++i )
    {
        CIExternalServiceHandler* handler = m_taskRegistry->FindService( services[ i ].GetClassName() );
        if ( GUCEF_NULL != handler )
            handler->Deactivate( services[ i ].GetClassName(), services[ i ].GetParameters(), *m_blackboard, *m_agent, nodeIndex );
    }
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::TickServices( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TServiceVector& services = state.m_definition->GetServices();
    for ( size_t i=0; i<services.size(); ++i )
    {
        state.m_serviceRemaining[ i ] -= deltaSeconds;
        state.m_serviceElapsed[ i ] += deltaSeconds;
        if ( state.m_serviceRemaining[ i ] > 0.0f )
            continue;

        CIExternalServiceHandler* handler = m_taskRegistry->FindService( services[ i ].GetClassName() );
        if ( GUCEF_NULL != handler )
            handler->Tick( services[ i ].GetClassName(), services[ i ].GetParameters(), *m_blackboard, *m_agent, nodeIndex, state.m_serviceElapsed[ i ] );
        state.m_serviceElapsed[ i ] = 0.0f;
        state.m_serviceRemaining[ i ] = NextInterval( services[ i ].GetInterval(), services[ i ].GetRandomDeviation() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::BuildMoveRequest( const UInt32 nodeIndex, CBehaveMoveRequest& request, UInt32& goalChangeCounter )
{GUCEF_TRACE;

    const CBehaviorTreeNodeDefinition& definition = *m_states[ nodeIndex ].m_definition;
    const CORE::CDataNode& parameters = definition.GetParameters();
    const bool isDirect = BTNODETYPE_MOVE_DIRECTLY_TOWARD == definition.GetNodeType();

    const CString keyName = CBehaveConfigSupport::ReadString( parameters, "key" );
    UInt32 keyIndex = 0;
    const CBlackboardValue* goal = GUCEF_NULL;
    if ( m_blackboard->FindKeyIndex( keyName, keyIndex ) )
        goal = m_blackboard->GetValue( keyIndex );
    if ( GUCEF_NULL == goal || !goal->IsSet() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeInstance: the goal key \"" << keyName << "\" of the move node \"" << definition.GetName() << "\" is not set" );
        return false;
    }

    request = CBehaveMoveRequest();
    if ( BLACKBOARDKEYTYPE_OBJECT == goal->GetKeyType() )
    {
        request.SetGoalObjectId( goal->GetObjectId() );
        MATH::TFloat32Vector3D location;
        if ( m_agent->GetLocationOf( goal->GetObjectId(), location ) )
            request.SetGoalLocation( location );
    }
    else if ( BLACKBOARDKEYTYPE_VECTOR == goal->GetKeyType() )
    {
        request.SetGoalLocation( goal->GetVector() );
    }
    else
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeInstance: the goal key \"" << keyName << "\" of the move node \"" << definition.GetName() << "\" is not an object or a vector" );
        return false;
    }

    request.SetAcceptableRadius( CBehaveConfigSupport::ReadFloat( parameters, "acceptableRadius", 5.0f ) );
    request.SetStrafeAllowed( CBehaveConfigSupport::ReadBool( parameters, "allowStrafe", false ) );
    request.SetAgentRadiusInReachTest( CBehaveConfigSupport::ReadBool( parameters, "reachTestIncludesAgentRadius", true ) );
    request.SetGoalRadiusInReachTest( CBehaveConfigSupport::ReadBool( parameters, "reachTestIncludesGoalRadius", true ) );
    request.SetMovingGoalTracked( CBehaveConfigSupport::ReadBool( parameters, "trackMovingGoal", true ) );
    request.SetGoalLocationProjected( CBehaveConfigSupport::ReadBool( parameters, "projectGoalLocation", !isDirect ) );
    request.SetPathfindingUsed( CBehaveConfigSupport::ReadBool( parameters, "usePathfinding", !isDirect ) );
    request.SetPartialPathAllowed( CBehaveConfigSupport::ReadBool( parameters, "allowPartialPath", true ) );
    request.SetFilterClass( CBehaveConfigSupport::ReadString( parameters, "filterClass" ) );
    goalChangeCounter = m_blackboard->GetChangeCounter( keyIndex );
    return true;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::StartMove( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    CBehaveMoveRequest request;
    UInt32 goalChangeCounter = 0;
    if ( !BuildMoveRequest( nodeIndex, request, goalChangeCounter ) )
        return BEHAVENODESTATUS_FAILED;
    if ( !m_agent->MoveTo( request, state.m_moveHandle ) )
        return BEHAVENODESTATUS_FAILED;
    state.m_moveRequest = request;
    state.m_goalChangeCounter = goalChangeCounter;
    return BEHAVENODESTATUS_RUNNING;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickMove( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const TBehaveMoveStatus moveStatus = m_agent->GetMoveStatus( state.m_moveHandle );
    if ( BEHAVEMOVESTATUS_SUCCEEDED == moveStatus )
    {
        state.m_moveHandle.Clear();
        return BEHAVENODESTATUS_SUCCEEDED;
    }
    if ( BEHAVEMOVESTATUS_IN_PROGRESS != moveStatus )
    {
        state.m_moveHandle.Clear();
        return BEHAVENODESTATUS_FAILED;
    }

    const CORE::CDataNode& parameters = state.m_definition->GetParameters();
    if ( !CBehaveConfigSupport::ReadBool( parameters, "observeBlackboardValue", false ) )
        return BEHAVENODESTATUS_RUNNING;

    UInt32 keyIndex = 0;
    if ( !m_blackboard->FindKeyIndex( CBehaveConfigSupport::ReadString( parameters, "key" ), keyIndex ) ||
         m_blackboard->GetChangeCounter( keyIndex ) == state.m_goalChangeCounter )
        return BEHAVENODESTATUS_RUNNING;

    CBehaveMoveRequest request;
    UInt32 goalChangeCounter = 0;
    if ( !BuildMoveRequest( nodeIndex, request, goalChangeCounter ) )
    {
        m_agent->AbortMove( state.m_moveHandle );
        state.m_moveHandle.Clear();
        return BEHAVENODESTATUS_FAILED;
    }
    state.m_goalChangeCounter = goalChangeCounter;

    const Float32 tolerance = CBehaveConfigSupport::ReadFloat( parameters, "observedValueTolerance", state.m_moveRequest.GetAcceptableRadius() * 0.95f );
    const MATH::TFloat32Vector3D moved = request.GetGoalLocation() - state.m_moveRequest.GetGoalLocation();
    if ( request.GetGoalObjectId() == state.m_moveRequest.GetGoalObjectId() && moved.GetLength() < tolerance )
        return BEHAVENODESTATUS_RUNNING;

    m_agent->AbortMove( state.m_moveHandle );
    state.m_moveHandle.Clear();
    if ( !m_agent->MoveTo( request, state.m_moveHandle ) )
        return BEHAVENODESTATUS_FAILED;
    state.m_moveRequest = request;
    return BEHAVENODESTATUS_RUNNING;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::StartSubTree( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CString treeName = CBehaveConfigSupport::ReadString( state.m_definition->GetParameters(), "tree" );
    TBehaviorTreeDefinitionNoLockPtr tree;
    if ( GUCEF_NULL == m_treeRegistry || !m_treeRegistry->Find( treeName, tree ) )
    {
        ReportMissing( "behavior tree", treeName );
        return BEHAVENODESTATUS_FAILED;
    }

    if ( GUCEF_NULL != state.m_subInstance )
    {
        GUCEF_DELETE state.m_subInstance;
        state.m_subInstance = GUCEF_NULL;
    }
    state.m_subInstance = GUCEF_NEW CBehaviorTreeInstance( tree, *m_blackboard, *m_agent, *m_taskRegistry, m_treeRegistry, m_random.NextUInt64() );
    return BEHAVENODESTATUS_RUNNING;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::EnterNode( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    state.m_status = BEHAVENODESTATUS_RUNNING;
    state.m_activeChild = NoIndex;
    state.m_isMainFinished = false;
    state.m_mainResult = BEHAVENODESTATUS_INACTIVE;
    ActivateServices( nodeIndex );

    const CBehaviorTreeNodeDefinition& definition = *state.m_definition;
    switch ( definition.GetNodeType() )
    {
        case BTNODETYPE_WAIT:
        {
            const Float32 waitTime = CBehaveConfigSupport::ReadFloat( definition.GetParameters(), "waitTime", 5.0f );
            const Float32 deviation = CBehaveConfigSupport::ReadFloat( definition.GetParameters(), "randomDeviation", 0.0f );
            state.m_remainingSeconds = NextInterval( waitTime, deviation );
            return state.m_remainingSeconds <= 0.0f ? BEHAVENODESTATUS_SUCCEEDED : BEHAVENODESTATUS_RUNNING;
        }
        case BTNODETYPE_MOVE_TO:
        case BTNODETYPE_MOVE_DIRECTLY_TOWARD:
        {
            return StartMove( nodeIndex );
        }
        case BTNODETYPE_EXTERNAL:
        {
            CIExternalTaskHandler* handler = m_taskRegistry->FindTask( definition.GetClassName() );
            if ( GUCEF_NULL == handler )
            {
                ReportMissing( "task", definition.GetClassName() );
                return BEHAVENODESTATUS_FAILED;
            }
            return handler->Start( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, nodeIndex );
        }
        case BTNODETYPE_RUN_BEHAVIOR:
        {
            return StartSubTree( nodeIndex );
        }
        default:
        {
            return BEHAVENODESTATUS_RUNNING;
        }
    }
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::FinishNode( const UInt32 nodeIndex, const TBehaveNodeStatus result )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    DeactivateServices( nodeIndex );
    state.m_status = BEHAVENODESTATUS_INACTIVE;
    state.m_activeChild = NoIndex;
    state.m_isMainFinished = false;
    state.m_moveHandle.Clear();
    if ( GUCEF_NULL != state.m_subInstance )
        state.m_subInstance->Abort();
    return result;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::AbortSubtree( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    if ( BEHAVENODESTATUS_RUNNING != state.m_status )
        return;

    for ( size_t i=0; i<state.m_childIndices.size(); ++i )
        AbortSubtree( state.m_childIndices[ i ] );

    const CBehaviorTreeNodeDefinition& definition = *state.m_definition;
    switch ( definition.GetNodeType() )
    {
        case BTNODETYPE_MOVE_TO:
        case BTNODETYPE_MOVE_DIRECTLY_TOWARD:
        {
            if ( state.m_moveHandle.IsValid() )
                m_agent->AbortMove( state.m_moveHandle );
            break;
        }
        case BTNODETYPE_EXTERNAL:
        {
            CIExternalTaskHandler* handler = m_taskRegistry->FindTask( definition.GetClassName() );
            if ( GUCEF_NULL != handler )
                handler->Abort( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, nodeIndex );
            break;
        }
        default:
        {
            break;
        }
    }
    FinishNode( nodeIndex, BEHAVENODESTATUS_FAILED );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickChild( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    const CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    if ( BEHAVENODESTATUS_RUNNING != state.m_status && BEHAVENODESTATUS_INACTIVE == state.m_pendingResult )
    {
        if ( !EvaluateDecorators( nodeIndex, true ) )
            return BEHAVENODESTATUS_FAILED;
    }
    return TickNode( nodeIndex, deltaSeconds );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickComposite( const UInt32 nodeIndex, const Float32 deltaSeconds, const bool isSelector )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    for ( ;; )
    {
        if ( NoIndex == state.m_activeChild )
            state.m_activeChild = 0;
        if ( state.m_activeChild >= state.m_childIndices.size() )
            return FinishNode( nodeIndex, isSelector ? BEHAVENODESTATUS_FAILED : BEHAVENODESTATUS_SUCCEEDED );

        const TBehaveNodeStatus result = TickChild( state.m_childIndices[ state.m_activeChild ], deltaSeconds );
        if ( BEHAVENODESTATUS_RUNNING == result )
            return BEHAVENODESTATUS_RUNNING;
        if ( isSelector ? BEHAVENODESTATUS_SUCCEEDED == result : BEHAVENODESTATUS_FAILED == result )
            return FinishNode( nodeIndex, result );
        ++state.m_activeChild;
    }
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickParallel( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    if ( state.m_childIndices.size() < 2 )
        return FinishNode( nodeIndex, BEHAVENODESTATUS_FAILED );
    state.m_activeChild = 0;

    const UInt32 mainIndex = state.m_childIndices[ 0 ];
    const UInt32 backgroundIndex = state.m_childIndices[ 1 ];

    if ( !state.m_isMainFinished )
    {
        const TBehaveNodeStatus mainResult = TickChild( mainIndex, deltaSeconds );
        if ( BEHAVENODESTATUS_RUNNING != mainResult )
        {
            state.m_isMainFinished = true;
            state.m_mainResult = mainResult;
            TBehaviorTreeParallelFinishMode finishMode = BTPARALLELFINISH_IMMEDIATE;
            CBehaveEnumNames::FromString( CBehaveConfigSupport::ReadString( state.m_definition->GetParameters(), "finishMode", "immediate" ), finishMode );
            if ( BTPARALLELFINISH_IMMEDIATE == finishMode )
            {
                AbortSubtree( backgroundIndex );
                return FinishNode( nodeIndex, mainResult );
            }
        }
    }

    const TBehaveNodeStatus backgroundResult = TickChild( backgroundIndex, deltaSeconds );
    if ( BEHAVENODESTATUS_RUNNING != backgroundResult && state.m_isMainFinished )
        return FinishNode( nodeIndex, state.m_mainResult );
    return BEHAVENODESTATUS_RUNNING;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickNode( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    if ( BEHAVENODESTATUS_INACTIVE != state.m_pendingResult )
    {
        const TBehaveNodeStatus result = state.m_pendingResult;
        state.m_pendingResult = BEHAVENODESTATUS_INACTIVE;
        return result;
    }

    const bool isEntered = BEHAVENODESTATUS_RUNNING != state.m_status;
    if ( isEntered )
    {
        const TBehaveNodeStatus startResult = EnterNode( nodeIndex );
        if ( BEHAVENODESTATUS_RUNNING != startResult )
            return FinishNode( nodeIndex, startResult );
    }
    else
    {
        TickServices( nodeIndex, deltaSeconds );
    }

    const CBehaviorTreeNodeDefinition& definition = *state.m_definition;
    switch ( definition.GetNodeType() )
    {
        case BTNODETYPE_SELECTOR:
        {
            return TickComposite( nodeIndex, deltaSeconds, true );
        }
        case BTNODETYPE_SEQUENCE:
        {
            return TickComposite( nodeIndex, deltaSeconds, false );
        }
        case BTNODETYPE_SIMPLE_PARALLEL:
        {
            return TickParallel( nodeIndex, deltaSeconds );
        }
        case BTNODETYPE_WAIT:
        {
            if ( !isEntered )
                state.m_remainingSeconds -= deltaSeconds;
            if ( state.m_remainingSeconds <= 0.0f )
                return FinishNode( nodeIndex, BEHAVENODESTATUS_SUCCEEDED );
            return BEHAVENODESTATUS_RUNNING;
        }
        case BTNODETYPE_MOVE_TO:
        case BTNODETYPE_MOVE_DIRECTLY_TOWARD:
        {
            const TBehaveNodeStatus result = TickMove( nodeIndex );
            return BEHAVENODESTATUS_RUNNING == result ? result : FinishNode( nodeIndex, result );
        }
        case BTNODETYPE_EXTERNAL:
        {
            if ( isEntered )
                return BEHAVENODESTATUS_RUNNING;
            CIExternalTaskHandler* handler = m_taskRegistry->FindTask( definition.GetClassName() );
            if ( GUCEF_NULL == handler )
                return FinishNode( nodeIndex, BEHAVENODESTATUS_FAILED );
            const TBehaveNodeStatus result = handler->Tick( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, nodeIndex, deltaSeconds );
            return BEHAVENODESTATUS_RUNNING == result ? result : FinishNode( nodeIndex, result );
        }
        case BTNODETYPE_RUN_BEHAVIOR:
        {
            if ( GUCEF_NULL == state.m_subInstance )
                return FinishNode( nodeIndex, BEHAVENODESTATUS_FAILED );
            const TBehaveNodeStatus result = state.m_subInstance->Update( deltaSeconds );
            return BEHAVENODESTATUS_RUNNING == result ? result : FinishNode( nodeIndex, result );
        }
        default:
        {
            return FinishNode( nodeIndex, BEHAVENODESTATUS_FAILED );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
