/*
 *  AssetWorkbenchLib: the person who shares the session of the workbench with an agent, as the session tools see them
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

#ifndef ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H
#define ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_COM_CMCPTOOLRESULT_H
#include "gucefCOM_CMcpToolResult.h"
#define GUCEF_COM_CMCPTOOLRESULT_H
#endif /* GUCEF_COM_CMCPTOOLRESULT_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchToolCommand;

/**
 *  A host with a person at the workbench (CWorkbenchAgentAccess) decides when the calls of the session tools run. The
 *  headless host has none: its calls run as they arrive. Set on the runtime of the tool set
 *  (CWorkbenchToolRuntime::SetSessionHost()); every method is for the main thread, between frames.
 *
 *  The turn rules, in the order CWorkbenchToolCommand asks for them for a call that changes something: writes are held
 *  while GetWriteHold() names a reason (HoldCommand() takes the command and posts it again when the reason is gone, or
 *  after inboxWaitMs so that it answers busy with the reason); then the seat; then the confirmation of the person
 *  (ConfirmCommand() takes the command and posts it again when allowed, or completes it with not-confirmed); then
 *  MayRun(). Calls that only read run at once.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CIWorkbenchSessionHost
{
    public:

    CIWorkbenchSessionHost( void ) {}

    virtual ~CIWorkbenchSessionHost() {}

    /** Why writes are held now: "paused", "modal-dialog" or "user-editing"; empty when they may run */
    virtual CORE::CString GetWriteHold( void ) = 0;

    /** Takes a copy of a command that is held */
    virtual void HoldCommand( const CWorkbenchToolCommand& command ) = 0;

    /** Whether the person confirms this call before it runs. A call that the document refuses anyway needs no question */
    virtual bool NeedsConfirmation( const CWorkbenchToolCommand& command ) = 0;

    /** Takes a copy of a command that waits for the person */
    virtual void ConfirmCommand( const CWorkbenchToolCommand& command ) = 0;

    /** Whether the call may change what the person sees now; false with an error code and the reason */
    virtual bool MayRun( const CORE::CString& toolName, const CORE::CDataNode& arguments, CORE::CString& code, CORE::CString& reason ) = 0;

    /** Before a turn of a command runs */
    virtual void OnTurnStarting( const CWorkbenchToolCommand& command ) = 0;

    /** After a turn of a command ran, or it ended without running; 'result' is GUCEF_NULL while it goes on */
    virtual void OnTurnEnded( const CWorkbenchToolCommand& command, const COM::CMcpToolResult* result ) = 0;

    /** Adds what the person does to the document of session_info: "user" and "agentAccess" */
    virtual void DescribeSession( CORE::CDataNode& document ) = 0;

    private:

    CIWorkbenchSessionHost( const CIWorkbenchSessionHost& src );
    CIWorkbenchSessionHost& operator=( const CIWorkbenchSessionHost& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CIWORKBENCHSESSIONHOST_H ? */
