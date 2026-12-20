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
const UInt32 CBehaviorTreeInstance::MaxSubTreeDepth = 32;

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
    , m_parent( GUCEF_NULL )
    , m_outermost( this )
    , m_subTreeDepth( 0 )
    , m_firstNodeId( 0 )
    , m_nextNodeId( 0 )
    , m_subTreeFirstNodeIds()
    , m_subTreeNodeCounts()
    , m_clock( 0.0 )
    , m_tagCooldownEnds()
    , m_isSubTreeDepthExceeded( false )
{GUCEF_TRACE;

    if ( !m_definition.IsNULL() && !m_definition->GetRoot().IsNULL() )
        BuildStates( m_definition->GetRoot().GetPointer(), NoIndex );
    m_nextNodeId = (UInt32) m_states.size();
}

/*-------------------------------------------------------------------------*/

CBehaviorTreeInstance::CBehaviorTreeInstance( const TBehaviorTreeDefinitionNoLockPtr& definition ,
                                              CBehaviorTreeInstance& parent                      ,
                                              const UInt32 runNodeId                             ,
                                              const UInt64 randomSeed                            )
    : m_definition( definition )
    , m_blackboard( parent.m_blackboard )
    , m_agent( parent.m_agent )
    , m_taskRegistry( parent.m_taskRegistry )
    , m_treeRegistry( parent.m_treeRegistry )
    , m_random( MATH::CPcg32( randomSeed, 54 ) )
    , m_states()
    , m_lastResult( BEHAVENODESTATUS_INACTIVE )
    , m_parent( &parent )
    , m_outermost( parent.m_outermost )
    , m_subTreeDepth( parent.m_subTreeDepth + 1 )
    , m_firstNodeId( 0 )
    , m_nextNodeId( 0 )
    , m_subTreeFirstNodeIds()
    , m_subTreeNodeCounts()
    , m_clock( 0.0 )
    , m_tagCooldownEnds()
    , m_isSubTreeDepthExceeded( false )
{GUCEF_TRACE;

    if ( !m_definition.IsNULL() && !m_definition->GetRoot().IsNULL() )
        BuildStates( m_definition->GetRoot().GetPointer(), NoIndex );
    m_firstNodeId = m_outermost->ReserveNodeIds( runNodeId, (UInt32) m_states.size() );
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
    m_states[ index ].m_decoratorSeconds.resize( definition->GetDecorators().size(), 0.0 );
    m_states[ index ].m_decoratorLimits.resize( definition->GetDecorators().size(), 0.0f );
    m_states[ index ].m_decoratorRuns.resize( definition->GetDecorators().size(), 0 );
    for ( size_t i=0; i<definition->GetDecorators().size(); ++i )
    {
        const CBehaviorTreeDecoratorDefinition& decorator = definition->GetDecorators()[ i ];
        if ( BTDECORATORTYPE_BLACKBOARD != decorator.GetDecoratorType() && BTDECORATORTYPE_EXTERNAL != decorator.GetDecoratorType() )
            m_states[ index ].m_hasFlowDecorators = true;
        if ( BTDECORATORTYPE_COOLDOWN == decorator.GetDecoratorType() && CBehaveConfigSupport::ReadBool( decorator.GetParameters(), "startCooled", false ) )
            StartCooldown( index, (UInt32) i );
    }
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
    m_states[ index ].m_childResults.resize( m_states[ index ].m_childIndices.size(), BEHAVENODESTATUS_INACTIVE );
    return index;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeInstance::GetNodeId( const UInt32 nodeIndex ) const
{GUCEF_TRACE;

    return m_firstNodeId + nodeIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeInstance::ReserveNodeIds( const UInt32 runNodeId, const UInt32 nodeCount )
{GUCEF_TRACE;

    // a run behavior node runs one sub tree at a time: its sub trees use the same ids, as long as the ids suffice
    TUInt32ToUInt32Map::const_iterator reserved = m_subTreeNodeCounts.find( runNodeId );
    if ( reserved != m_subTreeNodeCounts.end() && (*reserved).second >= nodeCount )
        return m_subTreeFirstNodeIds[ runNodeId ];

    const UInt32 firstNodeId = m_nextNodeId;
    m_nextNodeId += nodeCount;
    m_subTreeFirstNodeIds[ runNodeId ] = firstNodeId;
    m_subTreeNodeCounts[ runNodeId ] = nodeCount;
    return firstNodeId;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::Update( const Float32 deltaSeconds )
{GUCEF_TRACE;

    m_isSubTreeDepthExceeded = false;
    if ( GUCEF_NULL == m_parent )
        m_clock += deltaSeconds;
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
        if ( !EvaluateDecorators( 0, true, 0 ) )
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

Float32
CBehaviorTreeInstance::ReadNumber( const CORE::CDataNode& parameters, const char* name, const char* keyParameterName, const Float32 defaultValue ) const
{GUCEF_TRACE;

    const CString keyName = CBehaveConfigSupport::ReadString( parameters, keyParameterName );
    const CBlackboardValue* value = keyName.IsNULLOrEmpty() ? GUCEF_NULL : m_blackboard->GetValue( keyName );
    if ( GUCEF_NULL != value && value->IsSet() )
    {
        if ( BLACKBOARDKEYTYPE_FLOAT == value->GetKeyType() )
            return value->GetFloat();
        if ( BLACKBOARDKEYTYPE_INT == value->GetKeyType() || BLACKBOARDKEYTYPE_ENUM == value->GetKeyType() )
            return (Float32) value->GetInt();
    }
    return CBehaveConfigSupport::ReadFloat( parameters, name, defaultValue );
}

/*-------------------------------------------------------------------------*/

UInt32
CBehaviorTreeInstance::ReadCount( const CORE::CDataNode& parameters, const char* name, const char* keyParameterName, const UInt32 defaultValue ) const
{GUCEF_TRACE;

    const Float32 count = ReadNumber( parameters, name, keyParameterName, (Float32) defaultValue );
    return count > 0.0f ? (UInt32) count : 0;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::StartTagCooldown( const CString& tag, const Float32 seconds, const bool isAdded )
{GUCEF_TRACE;

    const Float64 now = m_outermost->m_clock;
    TStringToClockMap::iterator i = m_outermost->m_tagCooldownEnds.find( tag );
    if ( i == m_outermost->m_tagCooldownEnds.end() )
        m_outermost->m_tagCooldownEnds[ tag ] = now + seconds;
    else if ( isAdded && (*i).second > now )
        (*i).second += seconds;
    else
        (*i).second = now + seconds;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::StartCooldown( const UInt32 nodeIndex, const UInt32 decoratorIndex )
{GUCEF_TRACE;

    const CORE::CDataNode& parameters = m_states[ nodeIndex ].m_definition->GetDecorators()[ decoratorIndex ].GetParameters();
    const Float32 seconds = ReadNumber( parameters, "seconds", "secondsKey", 5.0f );
    const CString tag = CBehaveConfigSupport::ReadString( parameters, "tag" );
    if ( tag.IsNULLOrEmpty() )
        m_states[ nodeIndex ].m_decoratorSeconds[ decoratorIndex ] = m_outermost->m_clock + seconds;
    else if ( CBehaveConfigSupport::ReadBool( parameters, "startsCooldown", true ) )
        StartTagCooldown( tag, seconds, CBehaveConfigSupport::ReadBool( parameters, "addToExisting", false ) );
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::IsCooledDown( const UInt32 nodeIndex, const UInt32 decoratorIndex ) const
{GUCEF_TRACE;

    const CORE::CDataNode& parameters = m_states[ nodeIndex ].m_definition->GetDecorators()[ decoratorIndex ].GetParameters();
    const CString tag = CBehaveConfigSupport::ReadString( parameters, "tag" );
    if ( tag.IsNULLOrEmpty() )
        return m_outermost->m_clock >= m_states[ nodeIndex ].m_decoratorSeconds[ decoratorIndex ];
    TStringToClockMap::const_iterator i = m_outermost->m_tagCooldownEnds.find( tag );
    return i == m_outermost->m_tagCooldownEnds.end() || m_outermost->m_clock >= (*i).second;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::ResetDecorators( const UInt32 nodeIndex, const UInt32 firstDecorator )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
    for ( size_t i=firstDecorator; i<decorators.size(); ++i )
    {
        if ( BTDECORATORTYPE_REPEAT == decorators[ i ].GetDecoratorType() )
        {
            state.m_decoratorRuns[ i ] = 0;
            state.m_decoratorSeconds[ i ] = 0.0;
            state.m_decoratorLimits[ i ] = ReadNumber( decorators[ i ].GetParameters(), "timeLimit", "timeLimitKey", 0.0f );
        }
        else if ( BTDECORATORTYPE_TIME_LIMIT == decorators[ i ].GetDecoratorType() )
        {
            state.m_decoratorSeconds[ i ] = 0.0;
            state.m_decoratorLimits[ i ] = ReadNumber( decorators[ i ].GetParameters(), "seconds", "secondsKey", 5.0f );
        }
    }
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::ApplyDecorators( const UInt32 nodeIndex, const TBehaveNodeStatus result, const UInt32 decoratorCount )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
    TBehaveNodeStatus current = result;
    for ( UInt32 i=decoratorCount; i>0; --i )
    {
        const UInt32 index = i - 1;
        const CORE::CDataNode& parameters = decorators[ index ].GetParameters();
        const bool isSucceeded = BEHAVENODESTATUS_SUCCEEDED == current;
        switch ( decorators[ index ].GetDecoratorType() )
        {
            case BTDECORATORTYPE_INVERT:
            {
                current = isSucceeded ? BEHAVENODESTATUS_FAILED : BEHAVENODESTATUS_SUCCEEDED;
                break;
            }
            case BTDECORATORTYPE_FORCE_RESULT:
            {
                current = CBehaveConfigSupport::ReadString( parameters, "result", "succeeded" ) == "failed" ? BEHAVENODESTATUS_FAILED : BEHAVENODESTATUS_SUCCEEDED;
                break;
            }
            case BTDECORATORTYPE_COOLDOWN:
            {
                if ( isSucceeded || !CBehaveConfigSupport::ReadBool( parameters, "onSuccessOnly", false ) )
                    StartCooldown( nodeIndex, index );
                break;
            }
            case BTDECORATORTYPE_RUN_LIMIT:
            {
                TBehaviorTreeRunCountMode countMode = BTRUNCOUNT_ALL;
                CBehaveEnumNames::FromString( CBehaveConfigSupport::ReadString( parameters, "counts", "all" ), countMode );
                if ( BTRUNCOUNT_ALL == countMode || ( BTRUNCOUNT_SUCCEEDED == countMode ) == isSucceeded )
                    ++state.m_decoratorRuns[ index ];
                break;
            }
            case BTDECORATORTYPE_REPEAT:
            {
                ++state.m_decoratorRuns[ index ];
                const UInt32 count = ReadCount( parameters, "count", "countKey", 0 );
                const bool isStopped = ( 0 != count && state.m_decoratorRuns[ index ] >= count ) ||
                                       CBehaveConfigSupport::ReadBool( parameters, isSucceeded ? "stopOnSuccess" : "stopOnFailure", false ) ||
                                       ( state.m_decoratorLimits[ index ] > 0.0f && state.m_decoratorSeconds[ index ] >= state.m_decoratorLimits[ index ] ) ||
                                       ( !decorators[ index ].GetCondition().GetKeyName().IsNULLOrEmpty() &&
                                         decorators[ index ].GetCondition().Evaluate( *m_blackboard ) == decorators[ index ].IsConditionInverted() );
                if ( !isStopped )
                {
                    state.m_status = BEHAVENODESTATUS_RUNNING;
                    state.m_isRestartPending = true;
                    state.m_restartDecorator = index;
                    return BEHAVENODESTATUS_RUNNING;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
    return current;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::EvaluateDecorator( const UInt32 nodeIndex, const UInt32 decoratorIndex, const bool isDrawn )
{GUCEF_TRACE;

    const CBehaviorTreeDecoratorDefinition& decorator = m_states[ nodeIndex ].m_definition->GetDecorators()[ decoratorIndex ];
    bool result = false;
    switch ( decorator.GetDecoratorType() )
    {
        case BTDECORATORTYPE_BLACKBOARD:
        {
            result = decorator.GetCondition().Evaluate( *m_blackboard );
            break;
        }
        case BTDECORATORTYPE_EXTERNAL:
        {
            CIExternalDecoratorHandler* handler = m_taskRegistry->FindDecorator( decorator.GetClassName() );
            if ( GUCEF_NULL == handler )
            {
                ReportMissing( "decorator", decorator.GetClassName() );
                return false;
            }
            result = handler->Evaluate( decorator.GetClassName(), decorator.GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ) );
            break;
        }
        case BTDECORATORTYPE_COOLDOWN:
        {
            result = IsCooledDown( nodeIndex, decoratorIndex );
            break;
        }
        case BTDECORATORTYPE_CHANCE:
        {
            if ( !isDrawn )
                return 0 != m_states[ nodeIndex ].m_decoratorResults[ decoratorIndex ];
            result = m_random.NextFloat32() < ReadNumber( decorator.GetParameters(), "probability", "probabilityKey", 0.5f );
            break;
        }
        case BTDECORATORTYPE_RUN_LIMIT:
        {
            result = m_states[ nodeIndex ].m_decoratorRuns[ decoratorIndex ] < ReadCount( decorator.GetParameters(), "count", "countKey", 1 );
            break;
        }
        default:
        {
            return true;
        }
    }
    return decorator.IsConditionInverted() ? !result : result;
}

/*-------------------------------------------------------------------------*/

bool
CBehaviorTreeInstance::EvaluateDecorators( const UInt32 nodeIndex, const bool isRecorded, const UInt32 firstDrawn )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
    if ( decorators.empty() )
        return true;
    CBehaviorTreeNodeDefinition::TResultVector results;
    for ( size_t i=0; i<decorators.size(); ++i )
    {
        const bool result = EvaluateDecorator( nodeIndex, (UInt32) i, i >= firstDrawn );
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

        const bool result = EvaluateDecorator( nodeIndex, (UInt32) i, false );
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

    if ( HasObserver( nodeIndex, true ) && PollDecorators( nodeIndex, true ) && !EvaluateDecorators( nodeIndex, false, NoIndex ) )
    {
        // the decorators outside of the one that aborts the node get its result
        const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
        UInt32 aborting = 0;
        for ( size_t i=0; i<decorators.size(); ++i )
        {
            const TBehaviorTreeFlowAbortMode mode = decorators[ i ].GetFlowAbortMode();
            if ( 0 == state.m_decoratorResults[ i ] && ( BTFLOWABORT_BOTH == mode || BTFLOWABORT_SELF == mode ) )
            {
                aborting = (UInt32) i;
                break;
            }
        }
        AbortSubtree( nodeIndex, aborting );
        const TBehaveNodeStatus result = ApplyDecorators( nodeIndex, BEHAVENODESTATUS_FAILED, aborting );
        if ( BEHAVENODESTATUS_RUNNING != result )
            state.m_pendingResult = result;
        return true;
    }
    if ( state.m_isRestartPending )
        return false;

    const TBehaviorTreeNodeType nodeType = state.m_definition->GetNodeType();
    if ( BTNODETYPE_SELECTOR == nodeType || BTNODETYPE_SEQUENCE == nodeType )
    {
        const UInt32 running = state.m_activeChild;
        for ( UInt32 j=0; j<running && j<state.m_childOrder.size(); ++j )
        {
            const UInt32 childIndex = state.m_childOrder[ j ];
            if ( HasObserver( childIndex, false ) && PollDecorators( childIndex, false ) && EvaluateDecorators( childIndex, false, NoIndex ) )
            {
                if ( running < state.m_childOrder.size() )
                    AbortSubtree( state.m_childOrder[ running ] );
                state.m_activeChild = j;
                return true;
            }
        }
        if ( running < state.m_childOrder.size() )
            return CheckObservers( state.m_childOrder[ running ] );
        return false;
    }
    if ( BTNODETYPE_SIMPLE_PARALLEL == nodeType )
    {
        for ( size_t i=0; i<state.m_childIndices.size(); ++i )
            if ( CheckObservers( state.m_childIndices[ i ] ) )
                return true;
    }
    if ( BTNODETYPE_PARALLEL == nodeType )
    {
        bool isAborted = false;
        for ( size_t i=0; i<state.m_childIndices.size(); ++i )
            if ( CheckObservers( state.m_childIndices[ i ] ) )
                isAborted = true;
        return isAborted;
    }
    if ( BTNODETYPE_EXTERNAL_COMPOSITE == nodeType && state.m_activeChild < state.m_childIndices.size() )
        return CheckObservers( state.m_childIndices[ state.m_activeChild ] );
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
            handler->Activate( services[ i ].GetClassName(), services[ i ].GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ) );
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
            handler->Deactivate( services[ i ].GetClassName(), services[ i ].GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ) );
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
            handler->Tick( services[ i ].GetClassName(), services[ i ].GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ), state.m_serviceElapsed[ i ] );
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

    request.SetAcceptableRadius( ReadNumber( parameters, "acceptableRadius", "acceptableRadiusKey", 5.0f ) );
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

bool
CBehaviorTreeInstance::IsNestedIn( const CBehaviorTreeDefinition* definition ) const
{GUCEF_TRACE;

    for ( const CBehaviorTreeInstance* instance = this; GUCEF_NULL != instance; instance = instance->m_parent )
        if ( instance->m_definition.GetPointer() == definition )
            return true;
    return false;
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

    // without the second check a tree with several run behavior nodes that nest too deep tries every combination of them
    const bool isTooDeep = m_subTreeDepth >= MaxSubTreeDepth;
    if ( isTooDeep || ( m_outermost->m_isSubTreeDepthExceeded && IsNestedIn( tree.GetPointer() ) ) )
    {
        m_outermost->m_isSubTreeDepthExceeded = true;
        if ( isTooDeep && m_taskRegistry->MarkMissingReported( "behavior tree depth", treeName ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaviorTreeInstance: the behavior tree \"" << treeName << "\" is nested in more than " << MaxSubTreeDepth << " trees, the node \"" << state.m_definition->GetName() << "\" that runs it fails" );
        }
        return BEHAVENODESTATUS_FAILED;
    }

    // an instance that ran the same tree is used again: its cooldowns and run limits go on
    if ( GUCEF_NULL != state.m_subInstance && state.m_subInstance->m_definition.GetPointer() == tree.GetPointer() )
        return BEHAVENODESTATUS_RUNNING;
    if ( GUCEF_NULL != state.m_subInstance )
    {
        GUCEF_DELETE state.m_subInstance;
        state.m_subInstance = GUCEF_NULL;
    }
    state.m_subInstance = GUCEF_NEW CBehaviorTreeInstance( tree, *this, GetNodeId( nodeIndex ), m_random.NextUInt64() );
    return BEHAVENODESTATUS_RUNNING;
}

/*-------------------------------------------------------------------------*/

void
CBehaviorTreeInstance::MakeChildOrder( const UInt32 nodeIndex )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CORE::CDataNode& parameters = state.m_definition->GetParameters();
    TBehaviorTreeChildOrder childOrder = BTCHILDORDER_LISTED;
    CBehaveEnumNames::FromString( CBehaveConfigSupport::ReadString( parameters, "childOrder", "listed" ), childOrder );

    state.m_childOrder.clear();
    for ( size_t i=0; i<state.m_childIndices.size(); ++i )
        if ( BTCHILDORDER_WEIGHTED != childOrder || m_states[ state.m_childIndices[ i ] ].m_definition->GetWeight() > 0.0f )
            state.m_childOrder.push_back( state.m_childIndices[ i ] );

    if ( BTCHILDORDER_LISTED != childOrder )
    {
        for ( size_t first=0; first+1<state.m_childOrder.size(); ++first )
        {
            Float32 total = 0.0f;
            for ( size_t i=first; i<state.m_childOrder.size(); ++i )
                total += BTCHILDORDER_WEIGHTED == childOrder ? m_states[ state.m_childOrder[ i ] ].m_definition->GetWeight() : 1.0f;
            Float32 drawn = m_random.NextFloat32() * total;
            size_t selected = first;
            while ( selected+1 < state.m_childOrder.size() )
            {
                drawn -= BTCHILDORDER_WEIGHTED == childOrder ? m_states[ state.m_childOrder[ selected ] ].m_definition->GetWeight() : 1.0f;
                if ( drawn < 0.0f )
                    break;
                ++selected;
            }
            const UInt32 selectedChild = state.m_childOrder[ selected ];
            state.m_childOrder[ selected ] = state.m_childOrder[ first ];
            state.m_childOrder[ first ] = selectedChild;
        }
    }

    const UInt32 attempts = CBehaveConfigSupport::ReadUInt32( parameters, "attempts", 0 );
    if ( 0 != attempts && attempts < state.m_childOrder.size() )
        state.m_childOrder.resize( attempts );
    state.m_isReactive = CBehaveConfigSupport::ReadBool( parameters, "reactive", false );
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
    state.m_backgroundRuns = 0;
    state.m_childResult = BEHAVENODESTATUS_INACTIVE;
    for ( size_t i=0; i<state.m_childResults.size(); ++i )
        state.m_childResults[ i ] = BEHAVENODESTATUS_INACTIVE;
    ActivateServices( nodeIndex );

    const CBehaviorTreeNodeDefinition& definition = *state.m_definition;
    switch ( definition.GetNodeType() )
    {
        case BTNODETYPE_WAIT:
        {
            const Float32 waitTime = ReadNumber( definition.GetParameters(), "waitTime", "waitTimeKey", 5.0f );
            const Float32 deviation = ReadNumber( definition.GetParameters(), "randomDeviation", "randomDeviationKey", 0.0f );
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
            return handler->Start( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ) );
        }
        case BTNODETYPE_RUN_BEHAVIOR:
        {
            return StartSubTree( nodeIndex );
        }
        case BTNODETYPE_SELECTOR:
        case BTNODETYPE_SEQUENCE:
        {
            MakeChildOrder( nodeIndex );
            return BEHAVENODESTATUS_RUNNING;
        }
        case BTNODETYPE_START_COOLDOWN:
        {
            StartTagCooldown( CBehaveConfigSupport::ReadString( definition.GetParameters(), "tag" ),
                              ReadNumber( definition.GetParameters(), "seconds", "secondsKey", 5.0f ),
                              CBehaveConfigSupport::ReadBool( definition.GetParameters(), "addToExisting", false ) );
            return BEHAVENODESTATUS_SUCCEEDED;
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
CBehaviorTreeInstance::AbortSubtree( const UInt32 nodeIndex, const UInt32 firstDecorator )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    state.m_pendingResult = BEHAVENODESTATUS_INACTIVE;
    if ( BEHAVENODESTATUS_RUNNING != state.m_status )
        return;

    state.m_resumeChild = 0;
    if ( state.m_hasFlowDecorators )
    {
        const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
        for ( size_t i=firstDecorator; i<decorators.size(); ++i )
            if ( BTDECORATORTYPE_COOLDOWN == decorators[ i ].GetDecoratorType() &&
                 CBehaveConfigSupport::ReadBool( decorators[ i ].GetParameters(), "startOnAbort", true ) &&
                 !CBehaveConfigSupport::ReadBool( decorators[ i ].GetParameters(), "onSuccessOnly", false ) )
                StartCooldown( nodeIndex, (UInt32) i );
        if ( state.m_isRestartPending )
        {
            // the node finished its last run: its services, task and children do not run
            state.m_isRestartPending = false;
            state.m_status = BEHAVENODESTATUS_INACTIVE;
            return;
        }
    }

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
                handler->Abort( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ) );
            break;
        }
        case BTNODETYPE_EXTERNAL_COMPOSITE:
        {
            CIExternalCompositeHandler* handler = m_taskRegistry->FindComposite( definition.GetClassName() );
            if ( GUCEF_NULL != handler )
                handler->Abort( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ) );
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
        if ( !EvaluateDecorators( nodeIndex, true, 0 ) )
            return BEHAVENODESTATUS_FAILED;
    }
    return TickNode( nodeIndex, deltaSeconds );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickComposite( const UInt32 nodeIndex, const Float32 deltaSeconds, const bool isSelector )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    UInt32 interrupted = NoIndex;   // the child that ran in the previous update and that has not been reached yet
    if ( NoIndex == state.m_activeChild )
    {
        const bool isResumed = !isSelector && CBehaveConfigSupport::ReadBool( state.m_definition->GetParameters(), "resume", false );
        state.m_activeChild = isResumed ? state.m_resumeChild : 0;
    }
    else if ( state.m_isReactive && state.m_activeChild > 0 )
    {
        interrupted = state.m_activeChild;
        state.m_activeChild = 0;
    }

    while ( state.m_activeChild < state.m_childOrder.size() )
    {
        if ( interrupted == state.m_activeChild )
            interrupted = NoIndex;
        const TBehaveNodeStatus result = TickChild( state.m_childOrder[ state.m_activeChild ], deltaSeconds );
        const bool isDecided = isSelector ? BEHAVENODESTATUS_SUCCEEDED == result : BEHAVENODESTATUS_FAILED == result;
        if ( NoIndex != interrupted && ( isDecided || BEHAVENODESTATUS_RUNNING == result ) )
            AbortSubtree( state.m_childOrder[ interrupted ] );
        if ( BEHAVENODESTATUS_RUNNING == result )
            return BEHAVENODESTATUS_RUNNING;
        if ( isDecided )
        {
            state.m_resumeChild = state.m_activeChild;
            return FinishNode( nodeIndex, result );
        }
        ++state.m_activeChild;
    }
    state.m_resumeChild = 0;
    return FinishNode( nodeIndex, isSelector ? BEHAVENODESTATUS_FAILED : BEHAVENODESTATUS_SUCCEEDED );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickExternalComposite( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CBehaviorTreeNodeDefinition& definition = *state.m_definition;
    CIExternalCompositeHandler* handler = m_taskRegistry->FindComposite( definition.GetClassName() );
    if ( GUCEF_NULL == handler )
    {
        ReportMissing( "composite", definition.GetClassName() );
        return FinishNode( nodeIndex, BEHAVENODESTATUS_FAILED );
    }

    // a handler that goes on to select children that finish at once continues in the next update
    const UInt32 childCount = (UInt32) state.m_childIndices.size();
    for ( UInt32 selectionCount=0; selectionCount<=childCount; ++selectionCount )
    {
        if ( NoIndex == state.m_activeChild || BEHAVENODESTATUS_INACTIVE != state.m_childResult )
        {
            TBehaveNodeStatus result = BEHAVENODESTATUS_FAILED;
            const UInt32 selected = handler->SelectNextChild( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ), childCount, state.m_activeChild, state.m_childResult, result );
            if ( selected >= childCount )
                return FinishNode( nodeIndex, BEHAVENODESTATUS_SUCCEEDED == result ? BEHAVENODESTATUS_SUCCEEDED : BEHAVENODESTATUS_FAILED );
            state.m_activeChild = selected;
            state.m_childResult = BEHAVENODESTATUS_INACTIVE;
        }
        const TBehaveNodeStatus childResult = TickChild( state.m_childIndices[ state.m_activeChild ], deltaSeconds );
        if ( BEHAVENODESTATUS_RUNNING == childResult )
            return BEHAVENODESTATUS_RUNNING;
        state.m_childResult = childResult;
    }
    return BEHAVENODESTATUS_RUNNING;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickParallel( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
    const CORE::CDataNode& parameters = state.m_definition->GetParameters();
    const UInt32 childCount = (UInt32) state.m_childIndices.size();
    const bool isRepeated = CBehaveConfigSupport::ReadBool( parameters, "repeat", false );

    UInt32 successCount = 0;
    UInt32 failureCount = 0;
    for ( UInt32 i=0; i<childCount; ++i )
    {
        if ( isRepeated || BEHAVENODESTATUS_INACTIVE == state.m_childResults[ i ] )
        {
            const TBehaveNodeStatus result = TickChild( state.m_childIndices[ i ], deltaSeconds );
            state.m_childResults[ i ] = (UInt8) ( BEHAVENODESTATUS_RUNNING == result ? BEHAVENODESTATUS_INACTIVE : result );
        }
        if ( BEHAVENODESTATUS_SUCCEEDED == state.m_childResults[ i ] )
            ++successCount;
        else if ( BEHAVENODESTATUS_FAILED == state.m_childResults[ i ] )
            ++failureCount;
    }

    const UInt32 neededFailures = CBehaveConfigSupport::ReadUInt32( parameters, "failureCount", 0 );
    const UInt32 neededSuccesses = CBehaveConfigSupport::ReadUInt32( parameters, "successCount", 0 );
    const bool isFailed = failureCount >= ( 0 == neededFailures ? childCount : neededFailures );
    const bool isSucceeded = successCount >= ( 0 == neededSuccesses ? childCount : neededSuccesses );
    if ( !isFailed && !isSucceeded && ( isRepeated || successCount + failureCount < childCount ) )
        return BEHAVENODESTATUS_RUNNING;

    for ( UInt32 i=0; i<childCount; ++i )
        AbortSubtree( state.m_childIndices[ i ] );
    return FinishNode( nodeIndex, isSucceeded && !isFailed ? BEHAVENODESTATUS_SUCCEEDED : BEHAVENODESTATUS_FAILED );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickSimpleParallel( const UInt32 nodeIndex, const Float32 deltaSeconds )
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

    const UInt32 runLimit = CBehaveConfigSupport::ReadUInt32( state.m_definition->GetParameters(), "backgroundRuns", 0 );
    bool isBackgroundFinished = 0 != runLimit && state.m_backgroundRuns >= runLimit;
    if ( !isBackgroundFinished && BEHAVENODESTATUS_RUNNING != TickChild( backgroundIndex, deltaSeconds ) )
    {
        ++state.m_backgroundRuns;
        isBackgroundFinished = true;
    }
    if ( isBackgroundFinished && state.m_isMainFinished )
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
    if ( !state.m_hasFlowDecorators )
        return TickNodeType( nodeIndex, deltaSeconds );

    const CBehaviorTreeNodeDefinition::TDecoratorVector& decorators = state.m_definition->GetDecorators();
    if ( BEHAVENODESTATUS_RUNNING != state.m_status )
    {
        ResetDecorators( nodeIndex, 0 );
    }
    else
    {
        for ( UInt32 i=0; i<decorators.size(); ++i )
        {
            const TBehaviorTreeDecoratorType decoratorType = decorators[ i ].GetDecoratorType();
            if ( BTDECORATORTYPE_TIME_LIMIT != decoratorType && BTDECORATORTYPE_REPEAT != decoratorType )
                continue;
            state.m_decoratorSeconds[ i ] += deltaSeconds;
            if ( BTDECORATORTYPE_TIME_LIMIT == decoratorType && state.m_decoratorSeconds[ i ] >= state.m_decoratorLimits[ i ] )
            {
                AbortSubtree( nodeIndex, i );
                return ApplyDecorators( nodeIndex, BEHAVENODESTATUS_FAILED, i );
            }
        }
        if ( state.m_isRestartPending )
        {
            const UInt32 restartDecorator = state.m_restartDecorator;
            state.m_isRestartPending = false;
            state.m_status = BEHAVENODESTATUS_INACTIVE;
            if ( !EvaluateDecorators( nodeIndex, true, restartDecorator + 1 ) )
                return ApplyDecorators( nodeIndex, BEHAVENODESTATUS_FAILED, restartDecorator );
            ResetDecorators( nodeIndex, restartDecorator + 1 );
        }
    }

    const TBehaveNodeStatus result = TickNodeType( nodeIndex, deltaSeconds );
    return BEHAVENODESTATUS_RUNNING == result ? result : ApplyDecorators( nodeIndex, result, (UInt32) decorators.size() );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaviorTreeInstance::TickNodeType( const UInt32 nodeIndex, const Float32 deltaSeconds )
{GUCEF_TRACE;

    CBehaviorTreeNodeState& state = m_states[ nodeIndex ];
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
            return TickSimpleParallel( nodeIndex, deltaSeconds );
        }
        case BTNODETYPE_PARALLEL:
        {
            return TickParallel( nodeIndex, deltaSeconds );
        }
        case BTNODETYPE_EXTERNAL_COMPOSITE:
        {
            return TickExternalComposite( nodeIndex, deltaSeconds );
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
            const TBehaveNodeStatus result = handler->Tick( definition.GetClassName(), definition.GetParameters(), *m_blackboard, *m_agent, GetNodeId( nodeIndex ), deltaSeconds );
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
