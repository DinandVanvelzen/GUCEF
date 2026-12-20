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

#ifndef GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H
#define GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARD_H
#include "gucefBEHAVETREE_CBlackboard.h"
#define GUCEF_BEHAVETREE_CBLACKBOARD_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARD_H ? */

#ifndef GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#include "gucefBEHAVETREE_CIBehaveAgent.h"
#define GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#endif /* GUCEF_BEHAVETREE_CIBEHAVEAGENT_H ? */

#ifndef GUCEF_BEHAVETREE_MACROS_H
#include "gucefBEHAVETREE_macros.h"
#define GUCEF_BEHAVETREE_MACROS_H
#endif /* GUCEF_BEHAVETREE_MACROS_H ? */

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
 *  Runs the tasks of a behavior tree that the game implements, the tasks of the type external with the class name
 *  that the handler is registered for in the CBehaveTaskRegistry. The node id identifies the node among those of the tree
 *  instance that the application updates and of its sub trees, so that a handler that serves more than one node can keep
 *  the state of each. Instances of their own use the same ids: a handler that serves several agents keeps the state by agent
 *  and node id.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CIExternalTaskHandler
{
    public:

    CIExternalTaskHandler( void ) {}

    virtual ~CIExternalTaskHandler() {}

    /** Starts the task, @return running when the task continues in Tick(), or the result when it is done */
    virtual TBehaveNodeStatus Start( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) = 0;

    /** Continues a running task, @return running or the result */
    virtual TBehaveNodeStatus Tick( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds ) = 0;

    /** Stops a running task that the tree does not run anymore */
    virtual void Abort( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_BEHAVETREE_CIEXTERNALTASKHANDLER_H ? */
