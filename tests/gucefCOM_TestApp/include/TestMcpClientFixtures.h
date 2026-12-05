/*
 *  gucefCOM_TestApp: GUCEF test application for the COM module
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

#ifndef GUCEF_COM_TESTAPP_TESTMCPCLIENTFIXTURES_H
#define GUCEF_COM_TESTAPP_TESTMCPCLIENTFIXTURES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#include "gucefCORE_CIDataNodeSerializableTaskData.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLETASKDATA_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPJOBBRIDGE_H
#include "gucefCOM_CMcpJobBridge.h"
#define GUCEF_COM_CMCPJOBBRIDGE_H
#endif /* GUCEF_COM_CMCPJOBBRIDGE_H ? */

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the tests of CMcpClient share in gucefCOM_TestApp and gucefWEB_TestApp: the server side tools a client calls
 *  (a tool that fails, a tool with header parameters) and a job tool on a CMcpJobBridge, so that a tools/call of a
 *  client with the tasks extension becomes a task of the real server.
 */
namespace McpClientTest {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The steps a gated test job may take: before step n it waits until this is at least n */
inline GUCEF::MT::CTAtomic< GUCEF::UInt32 >&
JobRelease( void )
{
    static GUCEF::MT::CTAtomic< GUCEF::UInt32 > released( 0 );
    return released;
}

/*-------------------------------------------------------------------------*/

/** The task data of the test job: how many steps and whether they are gated */
class CJobTaskData : public GUCEF::CORE::CIDataNodeSerializableTaskData
{
    public:

    static const GUCEF::CORE::CString& TaskType( void ) { static const GUCEF::CORE::CString type = "TEST::McpClientJobTask"; return type; }

    GUCEF::UInt32 steps;
    bool gated;

    CJobTaskData( void ) : GUCEF::CORE::CIDataNodeSerializableTaskData(), steps( 3 ), gated( false ) {}
    CJobTaskData( const CJobTaskData& src ) : GUCEF::CORE::CIDataNodeSerializableTaskData( src ), steps( src.steps ), gated( src.gated ) {}
    virtual ~CJobTaskData() GUCEF_VIRTUAL_OVERRIDE {}

    virtual const GUCEF::CORE::CString& GetTaskTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return TaskType(); }
    virtual const GUCEF::CORE::CString& GetThreadPoolName( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF::CORE::CString::Empty; }
    virtual bool GetOnlyUseExistingThreadPool( void ) const GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool GetTaskCanBeQueued( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }
    virtual GUCEF::UInt32 GetTaskId( void ) const GUCEF_VIRTUAL_OVERRIDE { return 0; }
    virtual GUCEF::CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NEW CJobTaskData( *this ); }
    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { static const GUCEF::CORE::CString name = "McpClientTest::CJobTaskData"; return name; }
    virtual const char* GetCloneableTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE { return CloneableTypeName(); }
    static const char* CloneableTypeName( void ) { return "McpClientTest::CJobTaskData"; }

    virtual bool Serialize( GUCEF::CORE::CDataNode& domRootNode, const GUCEF::CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE
    {
        domRootNode.SetAttribute( "steps", steps );
        domRootNode.SetAttribute( "gated", gated );
        return true;
    }

    virtual bool Deserialize( const GUCEF::CORE::CDataNode& domRootNode, const GUCEF::CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CVariant stepsVar = domRootNode.GetAttributeValueOrChildValueByName( "steps" );
        if ( stepsVar.IsNULLOrEmpty() )
            return false;
        steps = stepsVar.AsUInt32( 3, true );
        gated = domRootNode.GetAttributeValueOrChildValueByName( "gated" ).AsBool( false, true );
        return true;
    }
};

/*-------------------------------------------------------------------------*/

/** One step per cycle; a gated step waits for JobRelease(); stops when asked to cancel */
class CJobTaskConsumer : public GUCEF::CORE::CTaskConsumer
{
    public:

    CJobTaskConsumer( void ) : GUCEF::CORE::CTaskConsumer(), m_step( 0 ) {}
    virtual ~CJobTaskConsumer() GUCEF_VIRTUAL_OVERRIDE {}

    virtual GUCEF::CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return CJobTaskData::TaskType(); }

    virtual bool OnTaskStart( GUCEF::CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_step = 0;
        return GUCEF::CORE::CTaskConsumer::OnTaskStart( task );
    }

    virtual bool OnTaskCycle( GUCEF::CORE::CTaskPtr task ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CJobTaskData* data = task.IsNULL() ? GUCEF_NULL : GUCEF::MT::CICloneable::CloneableAs< CJobTaskData >( task->GetTaskData() );
        const GUCEF::UInt32 steps = GUCEF_NULL != data ? data->steps : 3;
        const bool gated = GUCEF_NULL != data && data->gated;
        const GUCEF::UInt32 next = m_step + 1;
        for ( GUCEF::UInt32 waited=0; gated && waited<20000 && JobRelease().Load() < next; ++waited )
        {
            if ( task->IsCancellationRequested() )
                return false;
            GUCEF::MT::ThreadDelay( 1 );
        }
        if ( task->IsCancellationRequested() )
            return false;
        m_step = next;
        GUCEF::MT::ThreadDelay( 2 );
        ReportRunProgress( m_step, steps, "step " + GUCEF::CORE::ToString( m_step ) );
        return m_step >= steps;
    }

    virtual void OnTaskEnded( GUCEF::CORE::CTaskPtr task, bool wasForced ) GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CTaskConsumer::OnTaskEnded( task, wasForced );
    }

    private:

    GUCEF::UInt32 m_step;
};

typedef GUCEF::CORE::CTFactory< GUCEF::CORE::CTaskConsumer, CJobTaskConsumer, GUCEF::MT::CMutex > TJobTaskConsumerFactory;
typedef GUCEF::CORE::CTFactory< GUCEF::CORE::CIDataNodeSerializableTaskData, CJobTaskData, GUCEF::MT::CMutex > TJobTaskDataFactory;

inline bool&
JobTypesRegistered( void )
{
    static bool registered = false;
    return registered;
}

/** Registers the test job with the task manager, once */
inline void
RegisterJobTypes( void )
{
    static TJobTaskConsumerFactory consumerFactory;
    static TJobTaskDataFactory dataFactory;
    if ( JobTypesRegistered() )
        return;
    GUCEF::CORE::CTaskManager& taskManager = GUCEF::CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.RegisterTaskConsumerFactory( CJobTaskData::TaskType(), &consumerFactory );
    taskManager.RegisterTaskDataFactory( CJobTaskData::TaskType(), &dataFactory );
    JobTypesRegistered() = true;
}

/** Takes the test job from the task manager again: its factories do not outlive the tests, the task manager does */
inline void
UnregisterJobTypes( void )
{
    if ( !JobTypesRegistered() )
        return;
    GUCEF::CORE::CTaskManager& taskManager = GUCEF::CORE::CCoreGlobal::Instance()->GetTaskManager();
    taskManager.UnregisterTaskConsumerFactory( CJobTaskData::TaskType() );
    taskManager.UnregisterTaskDataFactory( CJobTaskData::TaskType() );
    JobTypesRegistered() = false;
}

/*-------------------------------------------------------------------------*/

/** "start_job": starts a test job and waits for it, which a client with the tasks extension gets as a task */
class CStartJobTool : public GUCEF::COM::CIMcpTool
{
    public:

    explicit CStartJobTool( GUCEF::COM::CMcpJobBridge& bridge ) : GUCEF::COM::CIMcpTool(), m_bridge( bridge ) {}

    virtual bool GetDescriptor( GUCEF::COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CDataNode input = GUCEF::COM::CMcpSchemaBuilder::Object();
        GUCEF::COM::CMcpSchemaBuilder::AddProperty( input, "steps", GUCEF::COM::CMcpSchemaBuilder::Integer( 1, 1000 ), true );
        GUCEF::COM::CMcpSchemaBuilder::AddProperty( input, "gated", GUCEF::COM::CMcpSchemaBuilder::Boolean() );
        GUCEF::COM::CMcpSchemaBuilder::AddProperty( input, "waitMs", GUCEF::COM::CMcpSchemaBuilder::Integer( 0, 60000 ) );
        descriptor.name = "start_job";
        descriptor.description = "Starts a job of the tests";
        descriptor.effect = GUCEF::COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.inputSchema = input;
        return true;
    }

    virtual GUCEF::COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF::COM::MCP_EXECUTION_CALLING_THREAD;
    }

    virtual GUCEF::COM::EMcpExecuteResult Execute( GUCEF::COM::CMcpRequestContext& context      ,
                                                   const GUCEF::CORE::CDataNode& arguments      ,
                                                   GUCEF::COM::CMcpToolResult& result           ,
                                                   GUCEF::COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {
        const GUCEF::UInt32 steps = arguments.GetAttributeValueOrChildValueByName( "steps" ).AsUInt32( 1, true );
        const bool gated = arguments.GetAttributeValueOrChildValueByName( "gated" ).AsBool( false, true );
        const GUCEF::UInt32 waitMs = arguments.GetAttributeValueOrChildValueByName( "waitMs" ).AsUInt32( 20000, true );

        GUCEF::CORE::CJobDefinition definition;
        definition.SetTaskTypeName( CJobTaskData::TaskType() );
        GUCEF::CORE::CDataNode payload( GUCEF_DATATYPE_OBJECT );
        payload.SetAttribute( "steps", steps );
        payload.SetAttribute( "gated", gated );
        definition.SetPayload( payload );

        GUCEF::COM::CMcpJobInfo job;
        GUCEF::CORE::CString error;
        const GUCEF::COM::CMcpJobBridge::EStartResult started = m_bridge.StartJob( context.GetPrincipal(), "test_job", definition, GUCEF::CORE::CString::Empty, GUCEF::CORE::CString::Empty, job, error );
        if ( GUCEF::COM::CMcpJobBridge::JOBSTART_STARTED != started && GUCEF::COM::CMcpJobBridge::JOBSTART_REPEATED != started )
        {
            GUCEF::COM::CMcpJobBridge::BuildErrorResult( "refused", error, false, result );
            return GUCEF::COM::MCP_EXECUTE_COMPLETE;
        }
        return m_bridge.Wait( context, job.jobId, waitMs, result );
    }

    private:

    GUCEF::COM::CMcpJobBridge& m_bridge;
};

/*-------------------------------------------------------------------------*/

/** "fail": a tool result with isError and the message of the "text" argument */
class CFailTool : public GUCEF::COM::CIMcpTool
{
    public:

    CFailTool( void ) : GUCEF::COM::CIMcpTool() {}

    virtual bool GetDescriptor( GUCEF::COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CDataNode input = GUCEF::COM::CMcpSchemaBuilder::Object();
        GUCEF::COM::CMcpSchemaBuilder::AddProperty( input, "text", GUCEF::COM::CMcpSchemaBuilder::String( 0, 256 ) );
        descriptor.name = "fail";
        descriptor.description = "Answers with a tool error";
        descriptor.effect = GUCEF::COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.inputSchema = input;
        return true;
    }

    virtual GUCEF::COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF::COM::MCP_EXECUTION_CALLING_THREAD;
    }

    virtual GUCEF::COM::EMcpExecuteResult Execute( GUCEF::COM::CMcpRequestContext& context      ,
                                                   const GUCEF::CORE::CDataNode& arguments      ,
                                                   GUCEF::COM::CMcpToolResult& result           ,
                                                   GUCEF::COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {
        result.SetError( arguments.GetAttributeValueOrChildValueByName( "text" ).AsString( "failed", true ) );
        return GUCEF::COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

/** "lookup": mirrors region, limit and dry into Mcp-Param headers, and answers with what it got */
class CHeaderParamTool : public GUCEF::COM::CIMcpTool
{
    public:

    CHeaderParamTool( void ) : GUCEF::COM::CIMcpTool() {}

    virtual bool GetDescriptor( GUCEF::COM::CMcpToolDescriptor& descriptor ) const GUCEF_VIRTUAL_OVERRIDE
    {
        GUCEF::CORE::CDataNode schema;
        GUCEF::COM::CJsonRpcEndpoint::ParseJsonText( "{\"type\":\"object\",\"properties\":{\"region\":{\"type\":\"string\",\"x-mcp-header\":\"Region\"},"
                                                     "\"limit\":{\"type\":\"integer\",\"x-mcp-header\":\"Limit\"},\"dry\":{\"type\":\"boolean\",\"x-mcp-header\":\"Dry\"},"
                                                     "\"query\":{\"type\":\"string\"}}}", schema );
        descriptor.name = "lookup";
        descriptor.description = "A tool with header parameters";
        descriptor.effect = GUCEF::COM::MCP_TOOLEFFECT_READ_ONLY;
        descriptor.inputSchema = schema;
        return true;
    }

    virtual GUCEF::COM::EMcpExecutionMode GetExecutionMode( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return GUCEF::COM::MCP_EXECUTION_CALLING_THREAD;
    }

    virtual GUCEF::COM::EMcpExecuteResult Execute( GUCEF::COM::CMcpRequestContext& context      ,
                                                   const GUCEF::CORE::CDataNode& arguments      ,
                                                   GUCEF::COM::CMcpToolResult& result           ,
                                                   GUCEF::COM::CMcpInputRequired& inputRequired ) GUCEF_VIRTUAL_OVERRIDE
    {
        result.AddText( "region " + arguments.GetAttributeValueOrChildValueByName( "region" ).AsString( "-", true ) +
                        " limit " + arguments.GetAttributeValueOrChildValueByName( "limit" ).AsString( "-", true ) );
        return GUCEF::COM::MCP_EXECUTE_COMPLETE;
    }
};

/*-------------------------------------------------------------------------*/

/** A job scheduler with the test job submittable and a job bridge on it, set as the task bridge of a server */
class CJobFixture
{
    public:

    GUCEF::CORE::JobSchedulerPtr scheduler;
    GUCEF::COM::CMcpJobBridge* bridge;
    GUCEF::COM::CMcpServer* server;
    bool ok;

    CJobFixture( void ) : scheduler(), bridge( GUCEF_NULL ), server( GUCEF_NULL ), ok( false ) {}

    ~CJobFixture() { Stop(); }

    bool Start( GUCEF::COM::CMcpServer& mcpServer, GUCEF::CORE::PulseGeneratorPtr pulseGenerator, const char* hostName, GUCEF::UInt32 taskPollIntervalMs = 50 )
    {
        RegisterJobTypes();
        GUCEF::CORE::CJobSchedulerSettings settings;
        settings.SetHostName( hostName );
        settings.SetDispatcherPoolName( GUCEF::CORE::CString( "test.mcpclient.dispatch." ) + hostName );
        settings.SetRunPoolName( GUCEF::CORE::CString( "test.mcpclient.run." ) + hostName );
        settings.SetMainThreadPoolName( GUCEF::CORE::CString( "test.mcpclient.main." ) + hostName );
        settings.SetStopTimeoutMs( 5000 );
        settings.SetProgressEventMinIntervalMs( 0 );
        scheduler = GUCEF::CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateJobScheduler( settings, pulseGenerator );
        if ( scheduler.IsNULL() )
            return false;
        GUCEF::CORE::CString error;
        scheduler->RegisterSubmittableTaskType( CJobTaskData::TaskType() );
        if ( !scheduler->Start( error ) )
            return false;
        bridge = GUCEF_NEW GUCEF::COM::CMcpJobBridge( scheduler );
        GUCEF::COM::CMcpJobBridgeSettings bridgeSettings;
        bridgeSettings.pollIntervalMs = 10;
        bridgeSettings.taskPollIntervalMs = taskPollIntervalMs;
        bridge->SetSettings( bridgeSettings );
        server = &mcpServer;
        server->SetTaskBridge( bridge );
        ok = server->GetToolRegistry().Register( GUCEF::COM::CIMcpToolPtr( GUCEF_NEW CStartJobTool( *bridge ) ), error );
        return ok;
    }

    void Stop( void )
    {
        JobRelease().Store( 100000 );
        if ( GUCEF_NULL != server )
        {
            server->GetToolRegistry().Unregister( "start_job" );
            server->SetTaskBridge( GUCEF_NULL );
            server = GUCEF_NULL;
        }
        GUCEF_DELETE bridge;
        bridge = GUCEF_NULL;
        if ( !scheduler.IsNULL() )
        {
            scheduler->Stop();
            GUCEF::CORE::CCoreGlobal::Instance()->GetTaskManager().UnregisterJobScheduler( scheduler->GetName() );
            scheduler.Unlink();
        }
    }
};

/*-------------------------------------------------------------------------*/

}; /* namespace McpClientTest */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_TESTAPP_TESTMCPCLIENTFIXTURES_H ? */
