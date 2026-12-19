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
 *  - A wait node waits waitTime plus or minus the random deviation. The time is counted from the update after the one that
 *    started the node.
 *  - A move node asks the agent to move and succeeds or fails with the movement.
 *  - The services of a node tick every interval, plus or minus the deviation, while the node runs; the first tick is one
 *    interval after the node started.
 *  - When the root finishes, Update() returns its result and the next Update() starts the tree again.
 *
 *  The definition, the blackboard, the agent and the registries have to stay alive as long as the instance. The instance is
 *  used by one thread at a time.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeInstance
{
    public:

    /** The value of an index that points at no node */
    static const UInt32 NoIndex;

    /**
     *  @param treeRegistry the trees that run behavior nodes run, may be GUCEF_NULL when the tree has no run behavior nodes
     *  @param randomSeed seeds the random deviations of waits and services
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

    CBehaviorTreeInstance( const CBehaviorTreeInstance& src );              /**< not implemented, no need */
    CBehaviorTreeInstance& operator=( const CBehaviorTreeInstance& src );   /**< not implemented, no need */

    UInt32 BuildStates( const CBehaviorTreeNodeDefinition* definition, const UInt32 parentIndex );

    TBehaveNodeStatus TickNode( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickChild( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickComposite( const UInt32 nodeIndex, const Float32 deltaSeconds, const bool isSelector );
    TBehaveNodeStatus TickParallel( const UInt32 nodeIndex, const Float32 deltaSeconds );
    TBehaveNodeStatus TickMove( const UInt32 nodeIndex );
    TBehaveNodeStatus EnterNode( const UInt32 nodeIndex );
    TBehaveNodeStatus FinishNode( const UInt32 nodeIndex, const TBehaveNodeStatus result );
    void AbortSubtree( const UInt32 nodeIndex );

    TBehaveNodeStatus StartMove( const UInt32 nodeIndex );
    bool BuildMoveRequest( const UInt32 nodeIndex, CBehaveMoveRequest& request, UInt32& goalChangeCounter );
    TBehaveNodeStatus StartSubTree( const UInt32 nodeIndex );

    void ActivateServices( const UInt32 nodeIndex );
    void DeactivateServices( const UInt32 nodeIndex );
    void TickServices( const UInt32 nodeIndex, const Float32 deltaSeconds );
    Float32 NextInterval( const Float32 interval, const Float32 deviation );

    bool EvaluateDecorator( const UInt32 nodeIndex, const UInt32 decoratorIndex );
    UInt32 GetObservedCounter( const CBehaviorTreeDecoratorDefinition& decorator ) const;
    bool EvaluateDecorators( const UInt32 nodeIndex, const bool isRecorded );
    bool HasObserver( const UInt32 nodeIndex, const bool isSelf ) const;
    bool PollDecorators( const UInt32 nodeIndex, const bool isSelf );
    bool CheckObservers( const UInt32 nodeIndex );

    void ReportMissing( const CString& kind, const CString& className );

    typedef GUCEF::vector< CBehaviorTreeNodeState >     TNodeStateVector;

    TBehaviorTreeDefinitionNoLockPtr m_definition;
    CBlackboard* m_blackboard;
    CIBehaveAgent* m_agent;
    CBehaveTaskRegistry* m_taskRegistry;
    const CBehaviorTreeRegistry* m_treeRegistry;
    MATH::CRandomStream m_random;
    TNodeStateVector m_states;
    TBehaveNodeStatus m_lastResult;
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
