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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREENODESTATE_H
#define GUCEF_BEHAVETREE_CBEHAVIORTREENODESTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeNodeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREENODEDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H
#include "gucefBEHAVETREE_CBehaveMoveRequest.h"
#define GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEMOVEREQUEST_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEMOVEHANDLE_H
#include "gucefBEHAVETREE_CBehaveMoveHandle.h"
#define GUCEF_BEHAVETREE_CBEHAVEMOVEHANDLE_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEMOVEHANDLE_H ? */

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

class CBehaviorTreeInstance;

/**
 *  The state of one node of a running behavior tree instance. Only the instance reads and writes it.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CBehaviorTreeNodeState
{
    public:

    CBehaviorTreeNodeState( void );

    ~CBehaviorTreeNodeState();

    private:

    friend class CBehaviorTreeInstance;

    typedef GUCEF::vector< UInt32 >     TIndexVector;
    typedef GUCEF::vector< UInt8 >      TFlagVector;
    typedef GUCEF::vector< Float32 >    TSecondsVector;
    typedef GUCEF::vector< Float64 >    TClockVector;

    const CBehaviorTreeNodeDefinition* m_definition;    /**< the node in the definition of the instance */
    UInt32 m_parentIndex;                               /**< index of the parent node in the instance, or the value of CBehaviorTreeInstance::NoIndex */
    TIndexVector m_childIndices;                        /**< indices of the child nodes in the instance */
    TBehaveNodeStatus m_status;                             /**< running while the node runs */
    TBehaveNodeStatus m_pendingResult;                      /**< the result that the parent gets when it asks for the node after the node was aborted */
    UInt32 m_activeChild;                               /**< the child of a composite that runs, or CBehaviorTreeInstance::NoIndex */
    Float32 m_remainingSeconds;                         /**< the time that a wait node still waits */
    CBehaveMoveHandle m_moveHandle;                         /**< the movement of a move node */
    CBehaveMoveRequest m_moveRequest;                       /**< the request that started the movement */
    UInt32 m_goalChangeCounter;                         /**< the change counter of the goal key when the movement was requested */
    CBehaviorTreeInstance* m_subInstance;               /**< the tree that a run behavior node runs, owned by the instance of this state */
    bool m_isMainFinished;                              /**< for a simple parallel: the main task finished */
    TBehaveNodeStatus m_mainResult;                         /**< for a simple parallel: the result of the main task */
    TFlagVector m_decoratorResults;                     /**< the result of each decorator when it was last evaluated */
    TIndexVector m_decoratorCounters;                   /**< the change counter of the observed key of each decorator when it was last evaluated */
    TClockVector m_decoratorSeconds;                    /**< the time each time limit or repeat decorator ran, the clock at which each cooldown ends */
    TSecondsVector m_decoratorLimits;                   /**< the seconds of each time limit, or after which each repeat decorator stops */
    TIndexVector m_decoratorRuns;                       /**< the runs that each repeat or run limit decorator counted */
    bool m_hasFlowDecorators;                           /**< the node has decorators that are more than a test of the blackboard or of a handler */
    bool m_isRestartPending;                            /**< a repeat decorator runs the node again at the next update */
    UInt32 m_restartDecorator;                          /**< the index of that decorator */
    bool m_isReactive;                                  /**< for a selector or sequence: starts at its first child at every update */
    TIndexVector m_childOrder;                          /**< for a selector or sequence: the indices in the instance of the children that it tries, in the order they run */
    TFlagVector m_childResults;                         /**< for a parallel: the TBehaveNodeStatus of each child, inactive for one that did not finish */
    UInt32 m_resumeChild;                               /**< for a sequence that resumes: the child it starts at */
    UInt32 m_backgroundRuns;                            /**< for a simple parallel: the runs of the background tree that finished */
    TBehaveNodeStatus m_childResult;                        /**< for an external composite: the result of the child that ran last */
    TSecondsVector m_serviceRemaining;                  /**< the seconds until the next tick of each service */
    TSecondsVector m_serviceElapsed;                    /**< the seconds since the previous tick of each service */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREENODESTATE_H ? */
