/*
 *  gucefAGENTIC_TestApp: tests of the gucefAGENTIC module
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_COM_CCOMGLOBAL_H
#include "gucefCOM_CComGlobal.h"
#define GUCEF_COM_CCOMGLOBAL_H
#endif /* GUCEF_COM_CCOMGLOBAL_H ? */

#ifndef GUCEF_COM_CMCPTOOLJOBS_H
#include "gucefCOM_CMcpToolJobs.h"
#define GUCEF_COM_CMCPTOOLJOBS_H
#endif /* GUCEF_COM_CMCPTOOLJOBS_H ? */

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#include "gucefWEB_CMcpStreamableHttpTransport.h"
#define GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H
#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPTRANSPORT_H ? */

#ifndef GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#include "gucefWEB_CMcpStaticBearerAuthenticator.h"
#define GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H ? */

#include "gucefAGENTIC_CDelegatedTasks.h"

#include "TestAgenticSupport.h"
#include "TestAgentic.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::AGENTIC;
using AGENTICTEST::Contains;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* TasksToken = "agentic-tasks-token-5150";

/*-------------------------------------------------------------------------*/

/**
 *  Stands for run_agent_task of gucefMcpLocalLlm: runs as a job of the MCP tasks extension, holds while 'Hold()' says so
 *  (or until it is cancelled) and ends with a result shaped as the one of the gateway, its report the task text.
 */
class CFakeAgentTask : public COM::CIMcpTool, public COM::CIMcpJobTool
{
    public:

    explicit CFakeAgentTask( COM::CMcpToolJobs& jobs )
        : calls( 0 ), holding( 1 ), holdStart( 0 ), inStart( 0 ), m_jobs( jobs )
    {
        m_jobs.RegisterTool( "run_agent_task", this );
    }

    virtual ~CFakeAgentTask()
    {
        m_jobs.UnregisterTool( "run_agent_task" );
    }

    virtual bool GetDescriptor( COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        descriptor.name = "run_agent_task";
        descriptor.description = "Stands for the agent of the tests";
        descriptor.inputSchema = COM::CMcpSchemaBuilder::Object();
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "profile", COM::CMcpSchemaBuilder::String( 1, 64, "profile" ), true );
        COM::CMcpSchemaBuilder::AddProperty( descriptor.inputSchema, "task", COM::CMcpSchemaBuilder::String( 1, 20000, "task" ), true );
        // the default access policy of the server offers read-only tools only
        descriptor.effect = COM::MCP_TOOLEFFECT_READ_ONLY;
        return true;
    }

    virtual COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE { return COM::MCP_EXECUTION_CALLING_THREAD; }

    virtual COM::EMcpExecuteResult Execute( COM::CMcpRequestContext& context       ,
                                            const CORE::CDataNode& arguments       ,
                                            COM::CMcpToolResult& result            ,
                                            COM::CMcpInputRequired& inputRequired  ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++calls;
        lastProfile = arguments.GetAttributeValue( "profile" ).AsString();
        inStart = 1;
        for ( UInt32 waited=0; 0 != holdStart && waited<30000; waited += 5 )
            MT::PrecisionDelay( 5 );
        inStart = 0;
        if ( m_jobs.Takes( context ) )
            return m_jobs.Defer( context, "run_agent_task", arguments, result );
        COM::CMcpContextRunHost host( context );
        Run( arguments, host, result );
        return COM::MCP_EXECUTE_COMPLETE;
    }

    virtual void Run( const CORE::CDataNode& arguments ,
                      COM::CIMcpRunHost& host          ,
                      COM::CMcpToolResult& result      ) GUCEF_VIRTUAL_OVERRIDE
    {
        bool cancelled = false;
        for ( UInt32 waited=0; 0 != holding && waited<30000; waited += 5 )
        {
            if ( host.IsCancellationRequested() )
            {
                cancelled = true;
                break;
            }
            MT::PrecisionDelay( 5 );
        }
        CORE::CDataNode structured( GUCEF_DATATYPE_OBJECT );
        structured.SetAttribute( "outcome", CORE::CString( cancelled ? "cancelled" : "done" ) );
        structured.SetAttribute( "endedBy", CORE::CString( cancelled ? "cancelled by the caller" : "the agent finished" ) );
        structured.SetAttribute( "report", "REPORT of: " + arguments.GetAttributeValue( "task" ).AsString() );
        CORE::CDataNode* changes = structured.AddChild( "changes", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* change = changes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        change->SetAttribute( "source", CORE::CString( "repo" ) );
        change->SetAttribute( "files", (UInt64) 2 );
        change->SetAttribute( "added", (UInt64) 3 );
        change->SetAttribute( "deleted", (UInt64) 1 );
        change->SetAttribute( "patch", CORE::CString( "task-1-repo.patch" ) );
        CORE::CDataNode* unchanged = changes->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        unchanged->SetAttribute( "source", CORE::CString( "docs" ) );
        unchanged->SetAttribute( "files", (UInt64) 0 );
        result.SetStructuredContent( structured );
    }

    volatile UInt32 calls;
    volatile UInt32 holding;
    volatile UInt32 holdStart;      /**< not 0: the call that starts the task waits before it answers */
    volatile UInt32 inStart;        /**< 1 while the call that starts the task waits */
    CORE::CString lastProfile;

    private:

    COM::CMcpToolJobs& m_jobs;
};

/*-------------------------------------------------------------------------*/

/** An MCP server with the fake run_agent_task, its protocol on a thread of its own */
class CTaskServer : public MT::CActiveObject
{
    public:

    CTaskServer( void )
        : MT::CActiveObject()
        , agent( GUCEF_NULL )
        , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
        , m_server( GUCEF_NULL )
        , m_transport()
        , m_jobs()
        , m_running( false )
    {
    }

    virtual ~CTaskServer()
    {
        if ( m_running )
            Deactivate( false, true );
        if ( GUCEF_NULL != m_server )
        {
            m_server->Stop( false );
            m_jobs.Stop();
            GUCEF_DELETE m_server;
        }
    }

    bool Start( void )
    {
        WEB::CWebGlobal::Instance();

        m_server = GUCEF_NEW COM::CMcpServer( m_pulseGenerator );
        CORE::CString error;
        agent = GUCEF_NEW CFakeAgentTask( m_jobs );
        if ( !m_server->GetToolRegistry().Register( COM::CIMcpToolPtr( agent ), error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CTaskServer: run_agent_task is not registered: " + error );
            return false;
        }

        m_transport = COM::CComGlobal::Instance()->GetMcpTransportFactory().Create( COM::CIMcpTransport::StreamableHttpTransportName );
        if ( m_transport.IsNULL() )
            return false;
        WEB::CMcpStreamableHttpTransport* http = static_cast< WEB::CMcpStreamableHttpTransport* >( m_transport.GetPointerAlways() );
        WEB::CIMcpHttpAuthenticatorPtr authenticator = WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::StaticBearerAuthenticatorName );
        WEB::CMcpStaticBearerAuthenticator* bearer = static_cast< WEB::CMcpStaticBearerAuthenticator* >( authenticator.GetPointerAlways() );
        bearer->SetToken( TasksToken );
        bearer->SetTokenLabel( "tasks" );
        http->SetAuthenticator( authenticator );
        m_server->AddTransport( m_transport );

        CORE::CString jobDir = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( jobDir, "gucefAGENTIC_TestApp_tasks" );
        if ( !m_jobs.Start( *m_server, jobDir, 4, "gucefAGENTIC_TestApp" ) )
            return false;
        if ( !m_server->Start() || !http->IsActive() )
            return false;
        m_running = true;
        return Activate( GUCEF_NULL, 1, 1 );
    }

    COM::CMcpClientPtr CreateClient( void ) const
    {
        const WEB::CMcpStreamableHttpTransport* http = static_cast< const WEB::CMcpStreamableHttpTransport* >( m_transport.GetPointerAlways() );
        CORE::CString tokenFile = CORE::RelativePath( "$CURWORKDIR$" );
        CORE::AppendToPath( tokenFile, "gucefAGENTIC_TestApp_tasks.token" );
        CORE::WriteStringAsTextFile( tokenFile, TasksToken );
        CORE::SetOwnerOnlyAccess( tokenFile );

        COM::CMcpClientSettings settings;
        settings.url = "http://127.0.0.1:" + CORE::UInt16ToString( http->GetBoundPort() ) + "/mcp";
        settings.tokenFile = tokenFile;
        settings.requestTimeoutMs = 10000;
        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        client->SetSettings( settings );
        return client;
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    CFakeAgentTask* agent;

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_pulseGenerator->ForceDirectPulse();
        MT::PrecisionDelay( 1 );
        return false;
    }

    private:

    CORE::PulseGeneratorPtr m_pulseGenerator;
    COM::CMcpServer* m_server;
    COM::CIMcpTransportPtr m_transport;
    COM::CMcpToolJobs m_jobs;
    bool m_running;
};

/*-------------------------------------------------------------------------*/

CDelegatedTasksPtr
MakeTasks( const CTaskServer& server )
{
    CDelegatedTasksPtr tasks( GUCEF_NEW CDelegatedTasks() );
    CDelegatedTaskKind kind;
    kind.name = "code";
    kind.use = "looks into code or changes it";
    kind.profile = "chat-tasks";
    kind.client = server.CreateClient();
    tasks->AddKind( kind );
    return tasks;
}

/*-------------------------------------------------------------------------*/

/** Pumps the jobs (on the pulse generator of the application) and follows the tasks until one finished */
bool
AwaitFinished( CDelegatedTasks& tasks, TDelegatedTaskVector& finished, UInt32 timeoutMs = 20000 )
{
    for ( UInt32 waited=0; waited<timeoutMs; waited += 5 )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        tasks.Pulse();
        tasks.TakeFinished( finished );
        if ( !finished.empty() )
            return true;
        MT::PrecisionDelay( 5 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
StateFilePath( void )
{
    CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, "gucefAGENTIC_TestApp_tasks.json" );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringMap
Origin( const char* conversation )
{
    CORE::CString::StringMap origin;
    origin[ "bot" ] = "jarvis";
    origin[ "conversation" ] = conversation;
    return origin;
}

/*-------------------------------------------------------------------------*/

/** Calls Start() once on a thread of its own, as soon as 'go' is set */
class CConcurrentStarter : public MT::CActiveObject
{
    public:

    CConcurrentStarter( CDelegatedTasksPtr tasks, const CORE::CString& title, volatile UInt32& go )
        : MT::CActiveObject()
        , started( false )
        , error()
        , m_tasks( tasks )
        , m_title( title )
        , m_go( go )
    {
    }

    virtual ~CConcurrentStarter()
    {
        Deactivate( false, true );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    volatile bool started;
    CORE::CString error;

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 0 == m_go )
        {
            MT::PrecisionDelay( 1 );
            return false;
        }
        CDelegatedTask task;
        started = m_tasks->Start( "@ann:example.org", Origin( "!room" ), "code", m_title, "task " + m_title, task, error );
        return true;
    }

    private:

    CDelegatedTasksPtr m_tasks;
    CORE::CString m_title;
    volatile UInt32& m_go;
};

/*-------------------------------------------------------------------------*/

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAgenticTaskTests( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: a delegated task starts at once, only its owner sees it, and its report and changes come once when it ends" )
        try
        {
            CTaskServer server;
            ASSERT_TRUE( server.Start() );
            CDelegatedTasksPtr tasks = MakeTasks( server );

            // a kind is there once, and only with a profile and a client
            CDelegatedTaskKind again = tasks->GetKinds()[ 0 ];
            ASSERT_FALSE( tasks->AddKind( again ) );
            again.name = "other";
            again.client.Unlink();
            ASSERT_FALSE( tasks->AddKind( again ) );

            CDelegatedTask started;
            CORE::CString error;
            ASSERT_FALSE( tasks->Start( "@ann:example.org", Origin( "!room" ), "nonsense", "x", "do it", started, error ) );
            ASSERT_TRUE( Contains( error, "no kind of task" ) );
            ASSERT_FALSE( tasks->Start( "@ann:example.org", Origin( "!room" ), "code", "x", "   ", started, error ) );

            ASSERT_TRUE( tasks->Start( "@ann:example.org", Origin( "!room" ), "code", "Look at the parser", "find the bug in the parser", started, error ) );
            ASSERT_TRUE( started.IsRunning() );
            ASSERT_FALSE( started.remoteId.IsNULLOrEmpty() );
            ASSERT_TRUE( "chat-tasks" == server.agent->lastProfile );

            // one at a time per owner, others are not affected
            CDelegatedTask second;
            ASSERT_FALSE( tasks->Start( "@ann:example.org", Origin( "!room" ), "code", "More", "something else", second, error ) );
            ASSERT_TRUE( Contains( error, "already has 1 task" ) );

            TDelegatedTaskVector list;
            tasks->GetTasksOf( "@bob:example.org", list );
            ASSERT_TRUE( list.empty() );
            CORE::CString message;
            ASSERT_FALSE( tasks->Cancel( "@bob:example.org", started.id, message ) );
            ASSERT_TRUE( Contains( message, "no task" ) );
            tasks->GetTasksOf( "@ann:example.org", list );
            ASSERT_TRUE( 1 == list.size() && list[ 0 ].id == started.id && list[ 0 ].IsRunning() );

            server.agent->holding = 0;
            TDelegatedTaskVector finished;
            ASSERT_TRUE( AwaitFinished( *tasks, finished ) );
            ASSERT_TRUE( 1 == finished.size() );
            if ( finished.empty() )
                throw 1;    // nothing to check further
            const CDelegatedTask& done = finished[ 0 ];
            ASSERT_TRUE( done.id == started.id );
            ASSERT_TRUE( CDelegatedTask::StateDone == done.state );
            ASSERT_TRUE( "done" == done.outcome );
            ASSERT_TRUE( Contains( done.report, "REPORT of: find the bug in the parser" ) );
            ASSERT_TRUE( Contains( done.changes, "repo: 2 files changed, +3 -1, kept for review as task-1-repo.patch" ) );
            ASSERT_FALSE( Contains( done.changes, "docs" ) );
            ASSERT_TRUE( "!room" == done.origin.find( "conversation" )->second );

            // reported once, still listed as finished, and a new one can start
            tasks->TakeFinished( finished );
            ASSERT_TRUE( finished.empty() );
            tasks->GetTasksOf( "@ann:example.org", list );
            ASSERT_TRUE( 1 == list.size() && !list[ 0 ].IsRunning() );
            server.agent->holding = 1;
            ASSERT_TRUE( tasks->Start( "@ann:example.org", Origin( "!room" ), "code", "More", "something else", second, error ) );
            ASSERT_TRUE( second.id != started.id );
            server.agent->holding = 0;
            ASSERT_TRUE( AwaitFinished( *tasks, finished ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the owner cancels a running task; the tools give the model status lines and never a report" )
        try
        {
            CTaskServer server;
            ASSERT_TRUE( server.Start() );
            CDelegatedTasksPtr tasks = MakeTasks( server );
            CDelegatedTaskTools tools( tasks, "@ann:example.org", Origin( "!room" ) );
            CDelegatedTaskTools others( tasks, "@bob:example.org", Origin( "!other" ) );
            ASSERT_TRUE( tools.CanChangeThings() );
            ASSERT_FALSE( tools.ReturnsUntrustedContent() );

            TChatToolVector offered;
            CORE::CString error;
            ASSERT_TRUE( tools.ListTools( offered, error ) );
            ASSERT_TRUE( 3 == offered.size() );
            ASSERT_TRUE( "task_start" == offered[ 0 ].name && "task_status" == offered[ 1 ].name && "task_cancel" == offered[ 2 ].name );

            CToolCall call;
            call.name = "task_start";
            call.arguments = "{\"kind\":\"code\",\"title\":\"Rename it\",\"task\":\"rename the class\"}";
            CORE::CString result;
            ASSERT_TRUE( tools.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result, "Started task T1" ) );

            call.name = "task_status";
            call.arguments = "{}";
            ASSERT_TRUE( tools.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result, "T1 \"Rename it\" (code): running" ) );
            ASSERT_TRUE( others.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result, "no background tasks" ) );

            call.name = "task_cancel";
            call.arguments = "{\"task\":\"T1\"}";
            ASSERT_FALSE( others.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( tools.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result, "being stopped" ) );

            TDelegatedTaskVector finished;
            ASSERT_TRUE( AwaitFinished( *tasks, finished ) );
            ASSERT_TRUE( 1 == finished.size() );
            if ( finished.empty() )
                throw 1;    // nothing to check further
            ASSERT_TRUE( CDelegatedTask::StateCancelled == finished[ 0 ].state );

            call.name = "task_status";
            call.arguments = "{}";
            ASSERT_TRUE( tools.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result, "T1 \"Rename it\" (code): cancelled" ) );
            ASSERT_FALSE( Contains( result, "REPORT" ) );

            call.name = "task_cancel";
            call.arguments = "{\"task\":\"T1\"}";
            ASSERT_FALSE( tools.CallTool( call, GUCEF_NULL, result ) );
            ASSERT_TRUE( Contains( result, "no longer running" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: with a state file a running task is followed again after a restart and reported once" )
        try
        {
            const CORE::CString stateFile = StateFilePath();
            CORE::DeleteFile( stateFile );
            CTaskServer server;
            ASSERT_TRUE( server.Start() );

            CDelegatedTask started;
            {
                CDelegatedTasksPtr tasks = MakeTasks( server );
                ASSERT_TRUE( tasks->SetStateFile( stateFile ) );
                CORE::CString error;
                ASSERT_TRUE( tasks->Start( "@ann:example.org", Origin( "!room" ), "code", "Long one", "a long task", started, error ) );
                ASSERT_TRUE( CORE::FileExists( stateFile ) );
            }

            CDelegatedTasksPtr restarted = MakeTasks( server );
            ASSERT_TRUE( restarted->SetStateFile( stateFile ) );
            TDelegatedTaskVector list;
            restarted->GetTasksOf( "@ann:example.org", list );
            ASSERT_TRUE( 1 == list.size() && list[ 0 ].id == started.id && list[ 0 ].IsRunning() && list[ 0 ].remoteId == started.remoteId );
            ASSERT_TRUE( "!room" == list[ 0 ].origin[ "conversation" ] );

            // the numbers go on where they were
            CDelegatedTask other;
            CORE::CString error;
            ASSERT_TRUE( restarted->Start( "@bob:example.org", Origin( "!other" ), "code", "Other", "another task", other, error ) );
            ASSERT_TRUE( other.id != started.id );

            server.agent->holding = 0;
            TDelegatedTaskVector finished;
            TDelegatedTaskVector all;
            for ( UInt32 round=0; round<2 && AwaitFinished( *restarted, finished ); ++round )
                all.insert( all.end(), finished.begin(), finished.end() );
            ASSERT_TRUE( 2 == all.size() );

            // a third instance has nothing more to report
            CDelegatedTasksPtr third = MakeTasks( server );
            ASSERT_TRUE( third->SetStateFile( stateFile ) );
            third->TakeFinished( finished );
            ASSERT_TRUE( finished.empty() );
            third->GetTasksOf( "@ann:example.org", list );
            ASSERT_TRUE( 1 == list.size() && CDelegatedTask::StateDone == list[ 0 ].state );
            CORE::DeleteFile( stateFile );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: RemoveTasksOf() while a Start() of the owner waits for the server drops that task and Start() fails" )
        try
        {
            const CORE::CString stateFile = StateFilePath();
            CORE::DeleteFile( stateFile );
            CTaskServer server;
            ASSERT_TRUE( server.Start() );
            CDelegatedTasksPtr tasks = MakeTasks( server );
            ASSERT_TRUE( tasks->SetStateFile( stateFile ) );

            server.agent->holdStart = 1;
            volatile UInt32 go = 1;
            CConcurrentStarter* starter = GUCEF_NEW CConcurrentStarter( tasks, "Secret plan", go );
            ASSERT_TRUE( starter->Activate( GUCEF_NULL, 0, 0 ) );
            for ( UInt32 waited=0; 0 == server.agent->inStart && waited<20000; waited += 5 )
                MT::PrecisionDelay( 5 );
            ASSERT_TRUE( 1 == server.agent->inStart );

            ASSERT_TRUE( 1 == tasks->RemoveTasksOf( "@ann:example.org" ) );
            server.agent->holdStart = 0;
            starter->WaitForThreadToFinish( 30000 );
            ASSERT_FALSE( starter->started );
            ASSERT_TRUE( Contains( starter->error, "removed" ) );
            GUCEF_DELETE starter;

            TDelegatedTaskVector list;
            tasks->GetTasksOf( "@ann:example.org", list );
            ASSERT_TRUE( list.empty() );
            CORE::CString state;
            if ( CORE::FileExists( stateFile ) )
                ASSERT_TRUE( CORE::LoadTextFileAsString( stateFile, state ) );
            ASSERT_FALSE( Contains( state, "Secret plan" ) );
            server.agent->holding = 0;
            CORE::DeleteFile( stateFile );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Start() of one owner on many threads at once keeps to the most tasks per owner" )
        try
        {
            const CORE::CString stateFile = StateFilePath();
            CORE::DeleteFile( stateFile );
            CTaskServer server;
            ASSERT_TRUE( server.Start() );
            CDelegatedTasksPtr tasks = MakeTasks( server );
            tasks->SetMaxPerOwner( 2 );
            ASSERT_TRUE( tasks->SetStateFile( stateFile ) );

            static const UInt32 starterCount = 8;
            volatile UInt32 go = 0;
            std::vector< CConcurrentStarter* > starters;
            for ( UInt32 i=0; i<starterCount; ++i )
            {
                starters.push_back( GUCEF_NEW CConcurrentStarter( tasks, "Job" + CORE::UInt32ToString( i ), go ) );
                ASSERT_TRUE( starters.back()->Activate( GUCEF_NULL, 0, 0 ) );
            }
            go = 1;
            UInt32 succeeded = 0;
            for ( UInt32 i=0; i<starterCount; ++i )
            {
                starters[ i ]->WaitForThreadToFinish( 30000 );
                if ( starters[ i ]->started )
                    ++succeeded;
                else
                    ASSERT_TRUE( Contains( starters[ i ]->error, "already has 2 task" ) );
                GUCEF_DELETE starters[ i ];
            }
            ASSERT_TRUE( 2 == succeeded );

            TDelegatedTaskVector list;
            tasks->GetTasksOf( "@ann:example.org", list );
            ASSERT_TRUE( 2 == list.size() && list[ 0 ].IsRunning() && list[ 1 ].IsRunning() );
            ASSERT_FALSE( list[ 0 ].remoteId.IsNULLOrEmpty() || list[ 1 ].remoteId.IsNULLOrEmpty() );

            // the state file holds the two tasks that started and nothing of the refused ones
            CDelegatedTasksPtr reloaded = MakeTasks( server );
            ASSERT_TRUE( reloaded->SetStateFile( stateFile ) );
            TDelegatedTaskVector reloadedList;
            reloaded->GetTasksOf( "@ann:example.org", reloadedList );
            ASSERT_TRUE( 2 == reloadedList.size() );

            server.agent->holding = 0;
            TDelegatedTaskVector finished;
            TDelegatedTaskVector all;
            for ( UInt32 round=0; round<2 && AwaitFinished( *tasks, finished ); ++round )
                all.insert( all.end(), finished.begin(), finished.end() );
            ASSERT_TRUE( 2 == all.size() );
            CORE::DeleteFile( stateFile );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
