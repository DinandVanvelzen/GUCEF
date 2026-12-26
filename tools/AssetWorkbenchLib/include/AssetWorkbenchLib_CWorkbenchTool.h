/*
 *  AssetWorkbenchLib: the base of the MCP tools of the session of the workbench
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOL_H
#define ASSETWORKBENCHLIB_CWORKBENCHTOOL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#include "gucefASSETSTORE_CAssetToolBase.h"
#define GUCEF_ASSETSTORE_CASSETTOOLBASE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLBASE_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#include "AssetWorkbenchLib_CWorkbenchToolRuntime.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOLRUNTIME_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM { class CMcpJobBridge; }
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CWorkbenchAutomation;

/**
 *  A tool of the session of the workbench. The descriptor comes from CWorkbenchToolCatalogue. Execute() is that of
 *  ASSETSTORE::CAssetToolBase (call gate, output filter); Compute() runs on the pool of the server and touches no state of the
 *  workbench: it checks the arguments (Validate()), checks the content gate for tools that make pictures, posts a
 *  CWorkbenchToolCommand to the inbox of the main thread and answers MCP_EXECUTE_DEFERRED. Before that a call of a tool that makes
 *  pictures takes one of maxCapturesPerMinute, a call of a tool outside the group read one of maxSessionEditsPerHour, both per
 *  principal (CAssetToolContext); a used up quota answers busy with the time of the next allowed call. On the main thread Run() does the work
 *  through CWorkbenchAutomation; a Run() that has to wait (a load, automatic weights) answers STEP_WAIT and runs again at a later
 *  frame, until it is done or its time is up ('lastTurn'). The command completes the request context.
 *
 *  Long work runs as a session job when the runtime has a job host (RunsAsJob()): Compute() then starts a job of the job bridge of
 *  the asset tools (task type CWorkbenchSessionJobTaskData::TaskTypePrefix + the name of the set, lane LaneName) whose task
 *  consumer posts the turns, and waits for it with CMcpJobBridge::Wait() (waitMs; the result of the tool when the job ends in time,
 *  the job object otherwise). job_status, job_list and job_cancel of the asset tools cover the job. A Run() of a job may leave its
 *  progress in call.state as progressDone, progressTotal and progressNote.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchTool : public ASSETSTORE::CAssetToolBase
{
    public:

    enum EStep
    {
        STEP_DONE = 0   ,   /**< the result is filled in */
        STEP_WAIT           /**< run again at a later frame */
    };

    /** What a call carries from the pool to its turns on the main thread */
    class ASSETWORKBENCHLIB_PUBLIC_CPP SCall
    {
        public:

        CORE::CString clientName;           /**< sanitised, at most 64 characters */
        UInt64 channelId;
        UInt64 seatId;                      /**< CWorkbenchToolRuntime::GetSeatId() of the caller */
        CORE::CString requestId;            /**< of the request that made the call, as text */
        UInt64 holdSinceMs;                 /**< when the turn rules started to hold it, 0 while it is not held */
        bool released;                      /**< held or asked about before: the wait in the inbox is over */
        bool confirmed;                     /**< the person allowed it */
        UInt32 attempt;                     /**< 0 for the first turn */
        UInt64 postedMs;
        UInt64 deadlineMs;
        bool gateChecked;
        bool gateAllowed;                   /**< the content gate allows pictures of the open asset */
        CORE::CString gateReason;
        CORE::CString gatePath;             /**< the open asset the gate was asked about */
        ASSETSTORE::CAssetToolContext::SContentTag gateTag;
        CORE::CDataNode state;              /**< what a call keeps between its turns */

        SCall( void );
    };

    CWorkbenchTool( CWorkbenchToolRuntimePtr runtime, const CORE::CString& name );

    virtual ~CWorkbenchTool() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE;

    const CWorkbenchToolRuntimePtr& GetRuntime( void ) const;

    /** On the main thread: the work of a turn of the call */
    virtual EStep Run( CWorkbenchAutomation& automation          ,
                       const CORE::CDataNode& arguments          ,
                       SCall& call                               ,
                       bool lastTurn                             ,
                       COM::CMcpToolResult& result               ,
                       ASSETSTORE::CAssetToolContext::TContentTagVector& tags ) = 0;

    /** The client name of a request as the session keeps it: letters, digits, '.', '_' and '-', at most 64, "unnamed" when empty */
    static CORE::CString SanitiseClientName( const CORE::CString& name );

    /** The sanitised client name of a request: what it names itself, else the User-Agent of a request over HTTP */
    static CORE::CString GetClientName( const COM::CMcpRequestContext& context );

    protected:

    /** On the pool: checks that need no state of the workbench; false with the reason */
    virtual bool Validate( const CORE::CDataNode& arguments, CORE::CString& problem ) const;

    /** Whether the call makes pictures of the open asset: the content gate is asked on the pool first */
    virtual bool MakesPictures( void ) const;

    /** On the pool, after Validate(): work with the asset store service the call needs; false with an error code and the reason */
    virtual bool Prepare( const CORE::CDataNode& arguments, SCall& call, CORE::CString& code, CORE::CString& problem );

    /** On the pool: whether the call is long work that runs as a session job when a job host is there */
    virtual bool RunsAsJob( const CORE::CDataNode& arguments ) const;

    public:

    /** On the main thread: a session job of the call was cancelled; stop the work it started */
    virtual void CancelRun( CWorkbenchAutomation& automation, SCall& call );

    /**
     *  On the main thread, after CancelRun() of a cancelled session job: takes back what the job committed on its own between
     *  the request to cancel and this turn, so that a cancelled job leaves it undone
     */
    virtual void RevertRun( CWorkbenchAutomation& automation, SCall& call );

    protected:

    virtual COM::EMcpExecuteResult Compute( COM::CMcpRequestContext& context      ,
                                            const CORE::CDataNode& arguments      ,
                                            COM::CMcpToolResult& result           ,
                                            COM::CMcpInputRequired& inputRequired ,
                                            SCallState& state                     ) GUCEF_VIRTUAL_OVERRIDE;

    /*
     *  For Run(), on the main thread
     */

    /** The short snapshot of the session (revision, open asset, mode, dirty, working copy) as the member "session" */
    void AddSnapshot( CWorkbenchAutomation& automation, CORE::CDataNode& document ) const;

    /** A tool execution error */
    void SetToolError( COM::CMcpToolResult& result, const CORE::CString& code, const CORE::CString& message, bool retryable ) const;

    /** The error of a status of the automation: not-found, invalid-arguments, not-possible, failed, not-own-change */
    void SetAutomationError( COM::CMcpToolResult& result, UInt32 status, const CORE::CString& message ) const;

    /** "brief" (the default), "normal" or "full" */
    static CORE::CString GetDetail( const CORE::CDataNode& arguments );

    /** The waitMs of the arguments within the settings */
    UInt32 GetWaitMs( const CORE::CDataNode& arguments ) const;

    static bool GetVector3( const CORE::CDataNode& arguments, const CORE::CString& name, Float64* values );

    /** For Run() of a session job: the progress the job reports */
    static void SetProgress( SCall& call, UInt64 done, UInt64 total, const CORE::CString& note );

    CWorkbenchToolRuntimePtr m_runtime;

    private:

    COM::EMcpExecuteResult StartJob( COM::CMcpRequestContext& context, const CORE::CDataNode& arguments, const SCall& call,
                                     COM::CMcpJobBridge& bridge, const CORE::CString& taskTypeName, COM::CMcpToolResult& result, SCallState& state );

    CWorkbenchTool( const CWorkbenchTool& src );
    CWorkbenchTool& operator=( const CWorkbenchTool& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTOOL_H ? */
