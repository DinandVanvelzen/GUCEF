/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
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

#ifndef GUCEF_COM_CMCPTOOLJOBS_H
#define GUCEF_COM_CMCPTOOLJOBS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_CORE_CJOBSCHEDULER_H
#include "gucefCORE_CJobScheduler.h"
#define GUCEF_CORE_CJOBSCHEDULER_H
#endif /* GUCEF_CORE_CJOBSCHEDULER_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPJOBBRIDGE_H
#include "gucefCOM_CMcpJobBridge.h"
#define GUCEF_COM_CMCPJOBBRIDGE_H
#endif /* GUCEF_COM_CMCPJOBBRIDGE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a long running tool call needs of whoever waits for it: the request of a client, or a job */
class GUCEF_COM_PUBLIC_CPP CIMcpRunHost
{
    public:

    virtual ~CIMcpRunHost() {}

    virtual bool IsCancellationRequested( void ) const = 0;

    /** 'total' below 0: unknown */
    virtual void ReportProgress( GUCEF::Float64 done, GUCEF::Float64 total, const GUCEF::CORE::CString& message ) = 0;
};

/*-------------------------------------------------------------------------*/

/** The request of a client that waits for the result of its call */
class GUCEF_COM_PUBLIC_CPP CMcpContextRunHost : public CIMcpRunHost
{
    public:

    explicit CMcpContextRunHost( GUCEF::COM::CMcpRequestContext& context );

    virtual bool IsCancellationRequested( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReportProgress( GUCEF::Float64 done, GUCEF::Float64 total, const GUCEF::CORE::CString& message ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    GUCEF::COM::CMcpRequestContext& m_context;
};

/*-------------------------------------------------------------------------*/

/** A tool whose calls can run as a job */
class GUCEF_COM_PUBLIC_CPP CIMcpJobTool
{
    public:

    virtual ~CIMcpJobTool() {}

    virtual void Run( const GUCEF::CORE::CDataNode& arguments ,
                      CIMcpRunHost& host                         ,
                      GUCEF::COM::CMcpToolResult& result      ) = 0;
};

/*-------------------------------------------------------------------------*/

/**
 *  Runs the long tool calls of clients that take tasks (the MCP tasks extension) as jobs: the call is answered with a
 *  task at once and the client asks for its outcome later, which is kept in a directory so it also survives a restart
 *  of the server. Calls of other clients block as ever and never come here. There is one of these per process.
 */
class GUCEF_COM_PUBLIC_CPP CMcpToolJobs : public GUCEF::CORE::CObservingNotifier
{
    public:

    CMcpToolJobs( void );
    virtual ~CMcpToolJobs() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Offers the tasks extension on 'server'
     *  @param directory   where the handles and results of tasks are kept
     *  @param parallel    jobs that can run or wait for a slot at the same time
     *  @param hostName    names the job scheduler, its thread pools and the log messages: the application's name
     *  @return false when jobs cannot run; the server then offers no tasks
     */
    bool Start( GUCEF::COM::CMcpServer& server, const GUCEF::CORE::CString& directory, GUCEF::UInt32 parallel, const GUCEF::CORE::CString& hostName );

    /** Cancels what runs and keeps the handles. Call after the server stopped */
    void Stop( void );

    void RegisterTool( const GUCEF::CORE::CString& name, CIMcpJobTool* tool );
    void UnregisterTool( const GUCEF::CORE::CString& name );

    /** True when this call is to run as a job: Defer() then */
    bool Takes( const GUCEF::COM::CMcpRequestContext& context ) const;

    /** Starts the job of a call and answers the call with its task */
    GUCEF::COM::EMcpExecuteResult Defer( GUCEF::COM::CMcpRequestContext& context ,
                                         const GUCEF::CORE::CString& toolName    ,
                                         const GUCEF::CORE::CDataNode& arguments ,
                                         GUCEF::COM::CMcpToolResult& result      );

    /** Runs the tool of a job; called on the thread of the job */
    bool RunJob( const GUCEF::CORE::CString& toolName    ,
                 const GUCEF::CORE::CDataNode& arguments ,
                 CIMcpRunHost& host                         ,
                 const GUCEF::CORE::CString& document    );

    private:

    CMcpToolJobs( const CMcpToolJobs& src );
    CMcpToolJobs& operator=( const CMcpToolJobs& src );

    void OnTimer( GUCEF::CORE::CNotifier* notifier, const GUCEF::CORE::CEvent& eventId, GUCEF::CORE::CICloneable* eventData );
    void SaveHandles( void );
    void RemoveOldResults( void );

    typedef std::map< GUCEF::CORE::CString, CIMcpJobTool* > TToolMap;

    GUCEF::CORE::JobSchedulerPtr m_scheduler;
    GUCEF::COM::CMcpJobBridge* m_bridge;
    GUCEF::COM::CIMcpJobResultBuilderPtr m_results;
    GUCEF::CORE::CTimer* m_timer;
    GUCEF::CORE::CString m_directory;
    GUCEF::CORE::CString m_hostName;
    GUCEF::CORE::CString m_savedHandles;       /**< as last written: the file is only replaced on a change */
    TToolMap m_tools;
    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::UInt32 m_documentCounter;
};

/*-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPTOOLJOBS_H ? */
