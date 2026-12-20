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

#ifndef GUCEF_BEHAVETREE_CIEXTERNALCOMPOSITEHANDLER_H
#define GUCEF_BEHAVETREE_CIEXTERNALCOMPOSITEHANDLER_H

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
 *  Decides for the nodes of the type externalComposite which of their children runs. The node id identifies the node as it does
 *  for the CIExternalTaskHandler.
 */
class GUCEF_BEHAVETREE_PUBLIC_CPP CIExternalCompositeHandler
{
    public:

    /** The child index that ends the node */
    enum { NoChild = 0xFFFFFFFF };

    CIExternalCompositeHandler( void ) {}

    virtual ~CIExternalCompositeHandler() {}

    /**
     *  Called when the node starts and each time the child that ran finished. A child that its conditions refuse finishes as failed.
     *  @param previousChild the index of the child that finished, NoChild when the node starts
     *  @param previousResult the result of that child, inactive when the node starts
     *  @param result is the result of the node when no child is selected, failed unless it is changed
     *  @return the index of the child to run, NoChild or an index that is too high to end the node
     */
    virtual UInt32 SelectNextChild( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const UInt32 childCount, const UInt32 previousChild, const TBehaveNodeStatus previousResult, TBehaveNodeStatus& result ) = 0;

    /** The tree does not run the node anymore */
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

#endif /* GUCEF_BEHAVETREE_CIEXTERNALCOMPOSITEHANDLER_H ? */
