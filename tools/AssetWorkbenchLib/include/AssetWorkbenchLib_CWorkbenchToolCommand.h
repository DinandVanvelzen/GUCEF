/*
 *  AssetWorkbenchLib: the command of a call of an MCP tool of the workbench, run on the main thread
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_CMCPREQUESTCONTEXT_H
#include "gucefCOM_CMcpRequestContext.h"
#define GUCEF_COM_CMCPREQUESTCONTEXT_H
#endif /* GUCEF_COM_CMCPREQUESTCONTEXT_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H
#include "AssetWorkbenchLib_CWorkbenchAutomationCommand.h"
#define ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHAUTOMATIONCOMMAND_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#include "AssetWorkbenchLib_CWorkbenchTool.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOL_H ? */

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

/**
 *  With a session host (CIWorkbenchSessionHost, a person at the workbench) a call that changes something runs only when the
 *  turn rules of the host let it: it is held while writes are held (busy with the reason after inboxWaitMs), asked about
 *  where the person confirms writes, and may be refused (user-active). A dry run of an edit changes nothing and runs as a
 *  read does.
 *
 *  The turn of a call of a CWorkbenchTool in the inbox of the main thread. It holds the tool (and so its runtime) and the request
 *  context. Execute() checks that the runtime is open, how long the call waited (busy after inboxWaitMs), and for tools that change
 *  the session the seat, then runs CWorkbenchTool::Run() with the author of the agent. A turn that has to wait posts a copy of
 *  itself for a later frame. Complete() ends the request context: the output filter of the tool context (FinishResult()) runs on
 *  the main thread for a result without pictures, and on a task of the pool for one with pictures, since the content gate asks the
 *  asset store service. A command that is not run completes the request with busy.
 *
 *  The turns of a session job (CWorkbenchSessionJobTaskConsumer) have the future of the job as their completion target instead
 *  of a request context: they run until the tool is done or jobTimeoutMs passed, leave the progress of the call in the job table
 *  of the runtime after every turn, stop the work (CWorkbenchTool::CancelRun()) when the job is asked to cancel, and complete the
 *  future with the finished tool result as its data.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchToolCommand : public CWorkbenchAutomationCommand
{
    public:

    /** The pool of the tasks that finish results with pictures */
    static const CORE::CString FinishPoolName;

    CWorkbenchToolCommand( const COM::CIMcpToolPtr& tool                  ,
                           const CWorkbenchToolRuntimePtr& runtime         ,
                           const COM::CMcpRequestContextPtr& context       ,
                           const CORE::CDataNode& arguments                ,
                           const CWorkbenchTool::SCall& call               );

    /** The turns of a session job: 'resultKey' names its entry in the job table of the runtime */
    CWorkbenchToolCommand( const COM::CIMcpToolPtr& tool                  ,
                           const CWorkbenchToolRuntimePtr& runtime         ,
                           const CORE::CFutureResultSource& job            ,
                           const CORE::CString& resultKey                  ,
                           const CORE::CDataNode& arguments                ,
                           const CWorkbenchTool::SCall& call               );

    CWorkbenchToolCommand( const CWorkbenchToolCommand& src );

    virtual ~CWorkbenchToolCommand() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsCancellationRequested( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CWorkbenchAutomation& automation, CWorkbenchAutomationResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Complete( const CWorkbenchAutomationResult& result ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Cancel( const CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether the call changes something: a write tool and not a dry run */
    static bool IsWriteCall( const CORE::CString& toolName, const CORE::CDataNode& arguments );

    /*
     *  For a session host that took the command (main thread)
     */

    const CORE::CString& GetToolName( void ) const;
    const CORE::CDataNode& GetArguments( void ) const;
    const CWorkbenchTool::SCall& GetCall( void ) const;
    /** Empty for the turns of a session job */
    const COM::CMcpRequestContextPtr& GetRequestContext( void ) const;
    bool IsJob( void ) const;
    /** Whether the caller or the job asked to stop it */
    bool IsAbandoned( void ) const;

    /** It was held or asked about: the next turn does not count the wait in the inbox */
    void Release( void );

    /** The person allowed it */
    void SetConfirmed( void );

    /** Completes the call with a tool error instead of running it */
    void Refuse( CWorkbenchAutomation& automation, const CORE::CString& code, const CORE::CString& message, bool retryable );

    private:

    CWorkbenchToolCommand& operator=( const CWorkbenchToolCommand& src );

    void Finish( void );

    void ReportProgress( void );

    COM::CIMcpToolPtr m_tool;
    CWorkbenchToolRuntimePtr m_runtime;
    COM::CMcpRequestContextPtr m_context;
    bool m_isJob;
    CORE::CFutureResultSource m_job;
    CORE::CString m_resultKey;
    CORE::CDataNode m_arguments;
    CWorkbenchTool::SCall m_call;
    bool m_hasResult;
    bool m_handedOn;
    COM::CMcpToolResult m_result;
    ASSETSTORE::CAssetToolContext::TContentTagVector m_tags;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLCOMMAND_H ? */
