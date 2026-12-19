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
