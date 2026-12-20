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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEINSTANCE_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREEINSTANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_CTRANDOMSTREAM_H
#include "gucefMATH_CTRandomStream.h"
#define GUCEF_MATH_CTRANDOMSTREAM_H
#endif /* GUCEF_MATH_CTRANDOMSTREAM_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREENODESTATE_H
#include "gucefBEHAVETREE_CBehaviorTreeNodeState.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREENODESTATE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREENODESTATE_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEREGISTRY_H
#include "gucefBEHAVETREE_CBehaviorTreeRegistry.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEREGISTRY_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEREGISTRY_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARD_H
#include "gucefBEHAVETREE_CBlackboard.h"
#define GUCEF_BEHAVETREE_CBLACKBOARD_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARD_H ? */

#ifndef GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#include "gucefBEHAVETREE_CIBehaveAgent.h"
#define GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#endif /* GUCEF_BEHAVETREE_CIBEHAVEAGENT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H
#include "gucefBEHAVETREE_CBehaveTaskRegistry.h"
#define GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H
#endif /* GUCEF_BEHAVETREE_CBEHAVETASKREGISTRY_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A behavior tree definition that runs: the state of its nodes, over a blackboard and an agent.
 *
 *  The nodes behave as those of the behavior trees of the Unreal Engine:
 *  - A selector runs its children in order until one succeeds, a sequence until one fails. A child whose decorators do not
 *    hold fails without running.
 *  - The decorators of a node are evaluated when the node is started. A decorator with the flow abort mode self aborts
 *    the node while it runs, when the condition stops to hold. A decorator with the mode lower priority makes the parent
 *    abort the sibling that runs and start again from the decorated node, when the condition starts to hold while a
 *    sibling of lower priority runs. Both does both. The changes are seen at the start of the next Update(), a change that
 *    is made and undone between two updates is not seen unless the decorator notifies on value changes.
 *  - The other decorators are described with CBehaviorTreeDecoratorDefinition. A repeat decorator runs its node at most once per
 *    update. The times of cooldowns and time limits are counted with the seconds given to Update(). Cooldowns and run
 *    limits keep their state while the instance exists, also those of sub trees.
 *  - A parallel node runs all its children in every update, an external composite runs the child that its handler selects.
 *  - A wait node waits waitTime plus or minus the random deviation. The time is counted from the update after the one that
 *    started the node.
 *  - A move node asks the agent to move and succeeds or fails with the movement.
 *  - The services of a node tick every interval, plus or minus the deviation, while the node runs; the first tick is one
 *    interval after the node started.
 *  - A run behavior node runs a tree of the registry as a sub tree. A tree may run itself, directly or through other trees.
 *    A run behavior node that would nest more than MaxSubTreeDepth sub trees fails, and for the rest of that update every
 *    run behavior node fails that would run a tree it is itself nested in.
 *  - When the root finishes, Update() returns its result and the next Update() starts the tree again.
 *
 *  Handlers get the id of the node they are called for. The id is unique among the nodes of the instance and of all the sub
 *  trees that run in it, and a node keeps it when it is started again. The ids of the nodes of the tree itself are their
 *  indices in depth first order, the ids of the nodes of sub trees come after them.
 *
 *  The definition, the blackboard, the agent and the registries have to stay alive as long as the instance. The instance is
 *  used by one thread at a time.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeInstance
{
    public:

    /** The value of an index that points at no node */
    static const UInt32 NoIndex;

    /** The number of sub trees that can be nested in each other */
    static const UInt32 MaxSubTreeDepth;

    /**
     *  @param treeRegistry the trees that run behavior nodes run, may be GUCEF_NULL when the tree has no run behavior nodes
     *  @param randomSeed seeds the random deviations of waits and services, the random child orders and the chance decorators
     */
    CBehaviorTreeInstance( const TBehaviorTreeDefinitionNoLockPtr& definition ,
                           CBlackboard& blackboard                            ,
                           CIBehaveAgent& agent                                   ,
                           CBehaveTaskRegistry& taskRegistry                      ,
                           const CBehaviorTreeRegistry* treeRegistry          ,
                           const UInt64 randomSeed                            );

    ~CBehaviorTreeInstance();

    /**
     *  Runs the tree for the time that passed since the previous update.
     *  @return running while the tree runs, the result of the root when it finished, failed for a tree without root
     */
    TBehaveNodeStatus Update( const Float32 deltaSeconds );

    /** Stops the nodes that run, the next Update() starts the tree again */
    void Abort( void );

    bool IsRunning( void ) const;

    /** The result of the last Update() */
    TBehaveNodeStatus GetLastResult( void ) const;

    UInt32 GetNodeCount( void ) const;

    /** True when a node of the name runs */
    bool IsNodeRunning( const CString& nodeName ) const;

    /** The names of the nodes that run, in the order of the tree */
    void GetRunningNodeNames( GUCEF::vector< CString >& names ) const;

    private:

    typedef GUCEF::vector< CBehaviorTreeNodeState >     TNodeStateVector;
    typedef GUCEF::map< UInt32, UInt32 >                TUInt32ToUInt32Map;
    typedef GUCEF::map< CString, Float64 >              TStringToClockMap;

    /** A sub tree that a run behavior node of the parent runs */
    CBehaviorTreeInstance( const TBehaviorTreeDefinitionNoLockPtr& definition ,
                           CBehaviorTreeInstance& parent                      ,
                           const UInt32 runNodeId                             ,
                           const UInt64 randomSeed                            );

    CBehaviorTreeInstance( const CBehaviorTreeInstance& src );              /**< not implemented, no need */
    CBehaviorTreeInstance& operator=( const CBehaviorTreeInstance& src );   /**< not implemented, no need */

    UInt32 BuildStates( const CBehaviorTreeNodeDefinition* definition, const UInt32 parentIndex );

    TBehaveNodeStatus TickNode( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickNodeType( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickChild( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickComposite( const UInt32 nodeIndex, const Float32 deltaSeconds, const bool isSelector );
    TBehaveNodeStatus TickSimpleParallel( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickExternalComposite( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickParallel( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickMove( const UInt32 nodeIndex );
    TBehaveNodeStatus EnterNode( const UInt32 nodeIndex );
    TBehaveNodeStatus FinishNode( const UInt32 nodeIndex, const TBehaveNodeStatus result );
    void AbortSubtree( const UInt32 nodeIndex, const UInt32 firstDecorator = 0 );
    void MakeChildOrder( const UInt32 nodeIndex );
    void ResetDecorators( const UInt32 nodeIndex, const UInt32 firstDecorator );
    TBehaveNodeStatus ApplyDecorators( const UInt32 nodeIndex, const TBehaveNodeStatus result, const UInt32 decoratorCount );
    bool IsCooledDown( const UInt32 nodeIndex, const UInt32 decoratorIndex ) const;
    void StartCooldown( const UInt32 nodeIndex, const UInt32 decoratorIndex );
    void StartTagCooldown( const CString& tag, const Float32 seconds, const bool isAdded );

    Float32 ReadNumber( const CORE::CDataNode& parameters, const char* name, const char* keyParameterName, const Float32 defaultValue ) const;
    UInt32 ReadCount( const CORE::CDataNode& parameters, const char* name, const char* keyParameterName, const UInt32 defaultValue ) const;
    TBehaveNodeStatus StartMove( const UInt32 nodeIndex );
    bool BuildMoveRequest( const UInt32 nodeIndex, CBehaveMoveRequest& request, UInt32& goalChangeCounter );
    TBehaveNodeStatus StartSubTree( const UInt32 nodeIndex );
    bool IsNestedIn( const CBehaviorTreeDefinition* definition ) const;

    UInt32 GetNodeId( const UInt32 nodeIndex ) const;
    UInt32 ReserveNodeIds( const UInt32 runNodeId, const UInt32 nodeCount );

    void ActivateServices( const UInt32 nodeIndex );
    void DeactivateServices( const UInt32 nodeIndex );
    void TickServices( const UInt32 nodeIndex, const Float32 deltaSeconds );
    Float32 NextInterval( const Float32 interval, const Float32 deviation );

    bool EvaluateDecorator( const UInt32 nodeIndex, const UInt32 decoratorIndex, const bool isDrawn );
    UInt32 GetObservedCounter( const CBehaviorTreeDecoratorDefinition& decorator ) const;
    bool EvaluateDecorators( const UInt32 nodeIndex, const bool isRecorded, const UInt32 firstDrawn );
    bool HasObserver( const UInt32 nodeIndex, const bool isSelf ) const;
    bool PollDecorators( const UInt32 nodeIndex, const bool isSelf );
    bool CheckObservers( const UInt32 nodeIndex );

    void ReportMissing( const CString& kind, const CString& className );

    TBehaviorTreeDefinitionNoLockPtr m_definition;
    CBlackboard* m_blackboard;
    CIBehaveAgent* m_agent;
    CBehaveTaskRegistry* m_taskRegistry;
    const CBehaviorTreeRegistry* m_treeRegistry;
    MATH::CRandomStream m_random;
    TNodeStateVector m_states;
    TBehaveNodeStatus m_lastResult;
    CBehaviorTreeInstance* m_parent;            /**< the instance that runs this one as a sub tree, GUCEF_NULL for the outermost instance */
    CBehaviorTreeInstance* m_outermost;         /**< the instance that the application updates, may be this one */
    UInt32 m_subTreeDepth;                      /**< the number of instances that this one is nested in */
    UInt32 m_firstNodeId;                       /**< the id of the first node of this instance */
    UInt32 m_nextNodeId;                        /**< outermost instance only: the first id that is not reserved */
    TUInt32ToUInt32Map m_subTreeFirstNodeIds;   /**< outermost instance only: the first id reserved for the sub tree of each run behavior node, by the id of that node */
    TUInt32ToUInt32Map m_subTreeNodeCounts;     /**< outermost instance only: the number of ids reserved for the sub tree of each run behavior node, by the id of that node */
    Float64 m_clock;                            /**< outermost instance only: the seconds of all updates */
    TStringToClockMap m_tagCooldownEnds;        /**< outermost instance only: the clock at which the cooldown of each tag ends */
    bool m_isSubTreeDepthExceeded;              /**< outermost instance only: a sub tree of the current update was refused because it nested too deep */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEINSTANCE_H ? */
