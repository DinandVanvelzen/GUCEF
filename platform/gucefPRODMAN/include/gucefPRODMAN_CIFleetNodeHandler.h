/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_PRODMAN_CIFLEETNODEHANDLER_H
#define GUCEF_PRODMAN_CIFLEETNODEHANDLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PRODMAN_CFLEETCOMMAND_H
#include "gucefPRODMAN_CFleetCommand.h"
#define GUCEF_PRODMAN_CFLEETCOMMAND_H
#endif /* GUCEF_PRODMAN_CFLEETCOMMAND_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODETARGET_H
#include "gucefPRODMAN_CFleetNodeTarget.h"
#define GUCEF_PRODMAN_CFLEETNODETARGET_H
#endif /* GUCEF_PRODMAN_CFLEETNODETARGET_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#include "gucefPRODMAN_CFleetNodeOrderStatus.h"
#define GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H
#endif /* GUCEF_PRODMAN_CFLEETNODEORDERSTATUS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a node does with the commands of a fleet hub. Implemented by the updater of the node; the node side of the
 *  protocol (CFleetNodeService for commands the hub pushes, CFleetNodeLink for those the node pulls) calls it the same
 *  way for both paths.
 *
 *  Every member answers at once with a decision and must return fast: the work (download, stage, switch, health
 *  check) runs elsewhere, a pool task for example, and its progress goes to the hub with CFleetNodeLink::ReportStatus().
 *  A command for an order the node already works on is answered as the first one was (ACCEPTED), without starting the
 *  work again: the hub sends a command again when it heard nothing, and the pull path hands out the command of the
 *  current state at every poll.
 *
 *  The members are called from the thread of the RPC handler of the node service and from the thread that pumps the
 *  node link, possibly at the same time: an implementation is thread safe. An exception thrown by a member is caught
 *  and answered as an internal error.
 */
class GUCEF_PRODMAN_PUBLIC_CPP CIFleetNodeHandler
{
    public:

    CIFleetNodeHandler( void );

    virtual ~CIFleetNodeHandler();

    /**
     *  Download, verify and stage the release the command names, keeping the target running.
     *
     *  @param command the order, product, channel, sequence, manifest digest and deadline; machineId is empty (the node
     *                is the machine), whether the command was pushed or pulled
     *  @param reason receives why the command is refused, or a note for any other decision
     */
    virtual TFleetNodeDecision OnPrepare( const CFleetCommand& command, CORE::CString& reason ) = 0;

    /** Switch the target to the release the command names (staged by an earlier prepare, or staged now when it is not) */
    virtual TFleetNodeDecision OnApply( const CFleetCommand& command, CORE::CString& reason ) = 0;

    /** Stop the work of the order that has not switched yet; ALREADY_DONE when there is nothing to stop */
    virtual TFleetNodeDecision OnAbort( const CORE::CString& orderId, CORE::CString& reason ) = 0;

    /** The state of the node in the orders it knows of, and its targets as it announces them */
    virtual void GetStatus( TFleetNodeOrderStatusVector& orders, TFleetNodeTargetVector& targets ) = 0;

    private:

    CIFleetNodeHandler( const CIFleetNodeHandler& src );              /**< not implemented */
    CIFleetNodeHandler& operator=( const CIFleetNodeHandler& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PRODMAN_CIFLEETNODEHANDLER_H ? */
